#pragma once
#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ORP_IPC_SERVICE_NAME  "orp:bg"
#define ORP_IPC_API_VERSION   0x00010000u
#define ORP_BG_STATUS_MAGIC   0x4742524Fu /* 'ORBG' */
#define ORP_BG_MAX_PATH       512
#define ORP_BG_MAX_TITLE      192
#define ORP_BG_MAX_ARTIST     128
#define ORP_BG_MAX_QUEUE      512

typedef enum OrpheusBgState {
    ORP_STATE_IDLE    = 0,
    ORP_STATE_OPENING = 1,
    ORP_STATE_PLAYING = 2,
    ORP_STATE_PAUSED  = 3,
    ORP_STATE_ERROR   = 4
} OrpheusBgState;

typedef enum OrpheusBgMode {
    ORP_MODE_LOOP_ALL = 0,
    ORP_MODE_LOOP_ONE = 1,
    ORP_MODE_SHUFFLE  = 2,
    ORP_MODE_COUNT    = 3
} OrpheusBgMode;

typedef enum OrpheusIpcCmd {
    ORP_CMD_GET_API_VERSION  = 0,
    ORP_CMD_GET_STATUS       = 1,
    ORP_CMD_PLAY_PATH        = 2,
    ORP_CMD_SET_PAUSED       = 3,
    ORP_CMD_STOP             = 4,
    ORP_CMD_NEXT             = 5,
    ORP_CMD_PREV             = 6,
    ORP_CMD_SEEK             = 7,
    ORP_CMD_SET_VOLUME       = 8,
    ORP_CMD_SET_MODE         = 9,
    ORP_CMD_QUEUE_CLEAR      = 10,
    ORP_CMD_QUEUE_ADD        = 11,
    ORP_CMD_QUEUE_PLAY_INDEX = 12,
    ORP_CMD_SCAN_LIBRARY     = 13,
    ORP_CMD_GET_QUEUE_ITEM   = 14
} OrpheusIpcCmd;

typedef struct OrpheusBgStatus {
    uint32_t magic;
    uint32_t state;
    uint32_t play_mode;
    int32_t  queue_index;
    uint32_t queue_count;
    float    volume;
    double   position_sec;
    double   duration_sec;
    uint32_t sample_rate;
    uint32_t channels;
    char     path[ORP_BG_MAX_PATH];
    char     title[ORP_BG_MAX_TITLE];
    char     artist[ORP_BG_MAX_ARTIST];
} OrpheusBgStatus;

typedef struct OrpheusBgQueueItem {
    char path[ORP_BG_MAX_PATH];
    char title[ORP_BG_MAX_TITLE];
} OrpheusBgQueueItem;

typedef struct OrpheusBgPlayIndexArgs {
    int32_t  index;
    uint32_t reserved;
    double   start_sec;
} OrpheusBgPlayIndexArgs;

/* Client API (available on __SWITCH__ builds: Orpheus.nro & OrpheusOverlay.ovl) */
int  orpheus_ipc_connect(void);
void orpheus_ipc_disconnect(void);
int  orpheus_ipc_is_connected(void);

int  orpheus_ipc_get_api_version(uint32_t* out_version);
int  orpheus_ipc_get_status(OrpheusBgStatus* out_status);
int  orpheus_ipc_play_path(const char* path, double start_sec);
int  orpheus_ipc_set_paused(uint32_t mode); /* 0=resume, 1=pause, 2=toggle */
int  orpheus_ipc_stop(void);
int  orpheus_ipc_next(void);
int  orpheus_ipc_prev(void);
int  orpheus_ipc_seek(double sec);
int  orpheus_ipc_set_volume(float vol);
int  orpheus_ipc_set_mode(uint32_t mode);
int  orpheus_ipc_queue_clear(void);
int  orpheus_ipc_queue_add(const char* path);
int  orpheus_ipc_queue_play_index(int32_t index, double start_sec);
int  orpheus_ipc_scan_library(uint32_t* out_count);
int  orpheus_ipc_get_queue_item(uint32_t index, OrpheusBgQueueItem* out_item);

#ifdef __cplusplus
}
#endif
