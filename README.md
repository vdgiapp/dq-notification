# dq-notification

[![GitHub release](https://img.shields.io/github/v/release/vdgiapp/dq-notification)](https://github.com/vdgiapp/dq-notification/releases)

> Dynamic queued notifications for SA-MP and open.mp.

![image0](Documentation/image0.png)
![image1](Documentation/image1.png)

Version 2.0 by Giapp (`vdgiapp`) removes YSI, uses PawnPlus dynamic containers, preserves spaces in text and introduces a clean `DQ_` API.

## Installation

```bash
sampctl package install vdgiapp/dq-notification
```

```pawn
#include <dq-notification>
```

## Requirements

- [PawnPlus](https://github.com/IS4Code/PawnPlus), including its runtime plugin.
- SA-MP or open.mp. The include prefers `<open.mp>` and falls back to `<a_samp>`.
- Optional: [samp-td-streamer](https://github.com/kristoisberg/samp-td-streamer), detected automatically with `#tryinclude`.

## Usage

```pawn
public OnPlayerConnect(playerid)
{
    DQ_AddNotification(
        playerid,
        "Welcome",
        "Spaces are preserved in version 2.0.",
        3000,
        1083,
        0x34506FFF,
        0xFFFFFFFF,
        0x00000096,
        0xFFFFFFFF
    );
    return 1;
}
```

## API

```pawn
DQ_AddNotification(
    playerid,
    const title[],
    const message[],
    display_time = 3000,
    soundid = 1083,
    title_bgcol = 877675007,
    title_col = -1,
    message_bgcol = 150,
    message_col = -1,
    bool:instant = false
);

DQ_AddInstantNotification(
    playerid,
    const title[],
    const message[],
    display_time = 3000,
    soundid = 1083,
    title_bgcol = 877675007,
    title_col = -1,
    message_bgcol = 150,
    message_col = -1
);

DQ_GetQueueSize(playerid);
DQ_ClearNotifications(playerid);
```

`DQ_AddNotification` returns the queue index or `DQ_INVALID_NOTIFICATION_ID` on failure. Notifications with identical title and message are deduplicated; their duration, sound and colors are updated instead of adding another queue entry.

Set `instant = true`, or call `DQ_AddInstantNotification`, to insert a notification at the front and show it immediately. The currently visible notification remains queued and restarts from its full display duration after the instant notification finishes.

## Changes in v2.0

- Removed YSI timers and hooks.
- Dynamic PawnPlus queue with explicit resource cleanup.
- Titles and messages are no longer limited to fixed 32/256-cell buffers.
- Spaces are stored directly instead of being replaced with underscores.
- Duplicate notification updates no longer leak temporary split lists.
- Textdraw allocation failures are handled.
- Added queue size and clear functions.
- Automatic disconnect and script-unload cleanup through PawnPlus callbacks.

See `test.pwn` for a runnable example with `/notify`, `/instant`, `/queue` and `/clear`.
