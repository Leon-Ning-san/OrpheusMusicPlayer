#ifndef IPC_COMMAND_HPP
#define IPC_COMMAND_HPP

// This file contains the IDs of sysmodule commands, along with a description of what they do.
// Note that the client can only send commands to the sysmodule, not the other way around!
namespace Ipc {
    enum class Command {
        Version = 0,        // Request version of sysmodule (always id 0)

        Resume,             // Resume playback
        Pause,              // Pause playback
        Previous,           // Jump to last played song
        Next,               // Skip to next song in queue

        GetVolume,          // Get volume level [double 0.0 - 100.0]
        SetVolume,          // Set volume level [double 0.0 - 100.0]

        Mute,               // Mute music
        Unmute,             // Unmute music

        GetSubQueue,        // Get sub-queue IDs
        SubQueueSize,       // Get sub-queue size

        AddToSubQueue,      // Add song ID to sub-queue
        RemoveFromSubQueue, // Remove song from sub-queue
        SkipSubQueueSongs,  // Skip forward in sub-queue

        GetQueue,           // Get play queue IDs
        QueueSize,          // Get number of songs in queue
        SetQueue,           // Set play queue IDs

        QueueIdx,           // Get current queue index
        SetQueueIdx,        // Set current queue index
        RemoveFromQueue,    // Remove song from queue

        GetRepeat,          // Get repeat mode
        SetRepeat,          // Set repeat mode

        GetShuffle,         // Get shuffle mode
        SetShuffle,         // Set shuffle mode

        GetSong,            // Get currently playing song ID (-1 if direct path mode or stopped)
        GetStatus,          // Get sysmodule status

        GetPosition,        // Get percentage played (0.0 - 100.0)
        SetPosition,        // Seek to percentage (0.0 - 100.0)

        GetPlayingFrom,     // Get 'playing from' text
        SetPlayingFrom,     // Set 'playing from' text

        RequestDBLock,      // Request exclusive DB lock
        ReleaseDBLock,      // Release exclusive DB lock

        ReloadConfig,       // Reload config file
        Reset,              // Reset playback and queues
        Quit,               // Properly terminate sysmodule

        // Extended path-based IPC commands (used by Orpheus.nro and fixed Overlay without SQLite DB)
        PlayPath,           // Play direct file path from startSec (in: double startSec, SendBuf: path)
        ClearPathQueue,     // Clear direct path queue
        AddPathToQueue,     // Append path to direct path queue (SendBuf: path)
        PlayPathIndex,      // Play path queue index from startSec (in: {int32_t idx, uint32_t res, double startSec})
        GetPathMeta,        // Get full runtime metadata struct TriPathMeta (RecvBuf: PathMeta)
        ScanMusicDir,       // Scan SD music roots into path queue (out: uint32_t count)
        SeekSeconds         // Seek to exact position in seconds (in: double sec)
    };
};

#endif
