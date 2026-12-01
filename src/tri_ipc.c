#include "tri_ipc.h"
#include <string.h>

#ifdef __SWITCH__
#include <switch.h>

enum {
    TRI_CMD_RESUME         = 1,
    TRI_CMD_PAUSE          = 2,
    TRI_CMD_SET_VOLUME     = 6,
    TRI_CMD_SET_REPEAT     = 21,
    TRI_CMD_SET_SHUFFLE    = 23,
    TRI_CMD_RESET          = 33,
    TRI_CMD_PLAY_PATH      = 35,
    TRI_CMD_CLEAR_PATHS    = 36,
    TRI_CMD_ADD_PATH       = 37,
    TRI_CMD_PLAY_PATH_IDX  = 38,
    TRI_CMD_GET_PATH_META  = 39
};

static Service g_tri_srv;
static int g_tri_connected = 0;

int tri_ipc_connect(void) {
    if (g_tri_connected && serviceIsActive(&g_tri_srv)) return 0;
    memset(&g_tri_srv, 0, sizeof(g_tri_srv));
    if (hosversionAtLeast(12, 0, 0)) {
        SmServiceName name = smEncodeName("tri");
        bool exists = false;
        Result chk = tipcDispatchInOut(smGetServiceSessionTipc(), 65100, name, exists);
        if (R_FAILED(chk) || !exists) {
            g_tri_connected = 0;
            return -1;
        }
    }
    Result rc = smGetService(&g_tri_srv, "tri");
    if (R_FAILED(rc)) {
        g_tri_connected = 0;
        return -1;
    }
    g_tri_connected = 1;
    return 0;
}

void tri_ipc_disconnect(void) {
    if (g_tri_connected && serviceIsActive(&g_tri_srv)) {
        serviceClose(&g_tri_srv);
    }
    memset(&g_tri_srv, 0, sizeof(g_tri_srv));
    g_tri_connected = 0;
}

int tri_ipc_is_connected(void) {
    return (g_tri_connected && serviceIsActive(&g_tri_srv)) ? 1 : 0;
}

static int ensure_connected(void) {
    if (tri_ipc_is_connected()) return 0;
    return tri_ipc_connect();
}

int tri_ipc_get_meta(TriBgMeta* out_meta) {
    if (!out_meta) return -1;
    memset(out_meta, 0, sizeof(*out_meta));
    if (ensure_connected() != 0) return -1;
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_GET_PATH_META,
        .buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_Out },
        .buffers = { { out_meta, sizeof(*out_meta) } },
    );
    if (R_FAILED(rc)) {
        tri_ipc_disconnect();
        return -1;
    }
    out_meta->path[TRI_BG_MAX_PATH - 1] = '\0';
    out_meta->title[TRI_BG_MAX_TITLE - 1] = '\0';
    out_meta->artist[TRI_BG_MAX_ARTIST - 1] = '\0';
    return (out_meta->magic == TRI_BG_META_MAGIC) ? 0 : -1;
}

int tri_ipc_play_path(const char* path, double start_sec) {
    if (!path || !path[0]) return -1;
    if (ensure_connected() != 0) return -1;
    char buf[TRI_BG_MAX_PATH];
    memset(buf, 0, sizeof(buf));
    strncpy(buf, path, sizeof(buf) - 1);
    Result rc = serviceDispatchIn(&g_tri_srv, TRI_CMD_PLAY_PATH, start_sec,
        .buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_In },
        .buffers = { { buf, sizeof(buf) } },
    );
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_pause(void) {
    if (ensure_connected() != 0) return -1;
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_PAUSE);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_resume(void) {
    if (ensure_connected() != 0) return -1;
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_RESUME);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_stop_playback(void) {
    if (ensure_connected() != 0) return -1;
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_RESET);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_set_volume(float vol_01) {
    if (ensure_connected() != 0) return -1;
    if (vol_01 < 0.0f) vol_01 = 0.0f;
    if (vol_01 > 1.0f) vol_01 = 1.0f;
    double v100 = (double)vol_01 * 100.0;
    Result rc = serviceDispatchIn(&g_tri_srv, TRI_CMD_SET_VOLUME, v100);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_set_mode(uint32_t orpheus_mode) {
    if (ensure_connected() != 0) return -1;
    /* TriPlayer::Repeat { Off=0, One=1, All=2 }, Shuffle { Off=0, On=1 } */
    u32 rep = 2;
    u32 shf = 0;
    if (orpheus_mode == 1) { /* MODE_LOOP_ONE */
        rep = 1;
        shf = 0;
    } else if (orpheus_mode == 2) { /* MODE_SHUFFLE */
        rep = 2;
        shf = 1;
    }
    Result r1 = serviceDispatchIn(&g_tri_srv, TRI_CMD_SET_REPEAT, rep);
    Result r2 = serviceDispatchIn(&g_tri_srv, TRI_CMD_SET_SHUFFLE, shf);
    return (R_SUCCEEDED(r1) && R_SUCCEEDED(r2)) ? 0 : -1;
}

int tri_ipc_queue_clear(void) {
    if (ensure_connected() != 0) return -1;
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_CLEAR_PATHS);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_queue_add(const char* path) {
    if (!path || !path[0]) return -1;
    if (ensure_connected() != 0) return -1;
    char buf[TRI_BG_MAX_PATH];
    memset(buf, 0, sizeof(buf));
    strncpy(buf, path, sizeof(buf) - 1);
    Result rc = serviceDispatch(&g_tri_srv, TRI_CMD_ADD_PATH,
        .buffer_attrs = { SfBufferAttr_HipcMapAlias | SfBufferAttr_In },
        .buffers = { { buf, sizeof(buf) } },
    );
    return R_SUCCEEDED(rc) ? 0 : -1;
}

int tri_ipc_queue_play_index(int32_t index, double start_sec) {
    if (ensure_connected() != 0) return -1;
    struct {
        int32_t  index;
        uint32_t reserved;
        double   start_sec;
    } args = { index, 0, start_sec };
    Result rc = serviceDispatchIn(&g_tri_srv, TRI_CMD_PLAY_PATH_IDX, args);
    return R_SUCCEEDED(rc) ? 0 : -1;
}

#else

int  tri_ipc_connect(void) { return -1; }
void tri_ipc_disconnect(void) {}
int  tri_ipc_is_connected(void) { return 0; }
int  tri_ipc_get_meta(TriBgMeta* out_meta) { (void)out_meta; return -1; }
int  tri_ipc_play_path(const char* path, double start_sec) { (void)path; (void)start_sec; return -1; }
int  tri_ipc_pause(void) { return -1; }
int  tri_ipc_resume(void) { return -1; }
int  tri_ipc_stop_playback(void) { return -1; }
int  tri_ipc_set_volume(float vol_01) { (void)vol_01; return -1; }
int  tri_ipc_set_mode(uint32_t orpheus_mode) { (void)orpheus_mode; return -1; }
int  tri_ipc_queue_clear(void) { return -1; }
int  tri_ipc_queue_add(const char* path) { (void)path; return -1; }
int  tri_ipc_queue_play_index(int32_t index, double start_sec) { (void)index; (void)start_sec; return -1; }

#endif
