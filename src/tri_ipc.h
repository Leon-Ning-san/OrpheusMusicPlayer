#pragma once
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TRI_BG_META_MAGIC   0x47425254u /* 'TRBG' */
#define TRI_BG_MAX_PATH     512
#define TRI_BG_MAX_TITLE    192
#define TRI_BG_MAX_ARTIST   128
#define TRI_BG_MAX_QUEUE    512

typedef enum TriBgStatusCode {
    TRI_STATUS_PLAYING = 0,
    TRI_STATUS_PAUSED  = 1,
    TRI_STATUS_STOPPED = 2,
    TRI_STATUS_ERROR   = 3
} TriBgStatusCode;

typedef struct TriBgMeta {
    uint32_t magic;
    uint32_t status;
    uint32_t repeat;
    uint32_t shuffle;
    int32_t  queue_index;
    uint32_t queue_count;
    float    volume;
    double   pos_sec;
    double   dur_sec;
    uint32_t sample_rate;
    uint32_t channels;
    char     path[TRI_BG_MAX_PATH];
    char     title[TRI_BG_MAX_TITLE];
    char     artist[TRI_BG_MAX_ARTIST];
} TriBgMeta;

int  tri_ipc_connect(void);
void tri_ipc_disconnect(void);
int  tri_ipc_is_connected(void);

int  tri_ipc_get_meta(TriBgMeta* out_meta);
int  tri_ipc_play_path(const char* path, double start_sec);
int  tri_ipc_pause(void);
int  tri_ipc_resume(void);
int  tri_ipc_stop_playback(void);
int  tri_ipc_set_volume(float vol_01);
int  tri_ipc_set_mode(uint32_t orpheus_mode);
int  tri_ipc_queue_clear(void);
int  tri_ipc_queue_add(const char* path);
int  tri_ipc_queue_play_index(int32_t index, double start_sec);

#ifdef __cplusplus
}
#endif
