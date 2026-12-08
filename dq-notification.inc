#if defined _INC_dq_notification
    #endinput
#endif
#define _INC_dq_notification

#if !defined _INC_open_mp && !defined _INC_a_samp
    #tryinclude <open.mp>
    #if !defined _INC_open_mp
        #include <a_samp>
    #endif
#endif

#include <PawnPlus>
#tryinclude <td-streamer-player>

#if defined _TDS_player_included || !defined _INC_open_mp
    #define DQ_PlayerTextDrawColour PlayerTextDrawColor
    #define DQ_PlayerTextDrawBoxColour PlayerTextDrawBoxColor
#else
    #define DQ_PlayerTextDrawColour PlayerTextDrawColour
    #define DQ_PlayerTextDrawBoxColour PlayerTextDrawBoxColour
#endif

#define DQ_NOTIFICATION_VERSION "2.0.0"
#define DQ_INVALID_NOTIFICATION_ID (-1)

enum _:E_DQ_DATA
{
    String:DQ_TITLE,
    String:DQ_MESSAGE,
    DQ_DISPLAY_TIME,
    DQ_SOUND_ID,
    DQ_TITLE_BACKGROUND,
    DQ_TITLE_COLOUR,
    DQ_MESSAGE_BACKGROUND,
    DQ_MESSAGE_COLOUR
};

static List:DQ_Queues[MAX_PLAYERS];
static DQ_Timers[MAX_PLAYERS];
static bool:DQ_Active[MAX_PLAYERS];
static PlayerText:DQ_TitleTextDraw[MAX_PLAYERS];
static PlayerText:DQ_MessageTextDraw[MAX_PLAYERS];

static stock bool:DQ_IsPlayerValid(playerid)
{
    return playerid >= 0 && playerid < MAX_PLAYERS;
}

static stock DQ_DeleteItem(const item[E_DQ_DATA])
{
    if (str_valid(item[DQ_TITLE])) str_delete(item[DQ_TITLE]);
    if (str_valid(item[DQ_MESSAGE])) str_delete(item[DQ_MESSAGE]);
    return 1;
}

static stock DQ_ClearQueue(playerid)
{
    if (!DQ_IsPlayerValid(playerid) || !list_valid(DQ_Queues[playerid])) return 0;
    new item[E_DQ_DATA];
    for (new index, count = list_size(DQ_Queues[playerid]); index < count; index++)
{
        list_get_arr(DQ_Queues[playerid], index, item);
        DQ_DeleteItem(item);
    }
    list_clear(DQ_Queues[playerid]);
    return 1;
}

static stock DQ_DestroyTextDraws(playerid)
{
    if (DQ_TitleTextDraw[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, DQ_TitleTextDraw[playerid]);
    if (DQ_MessageTextDraw[playerid] != PlayerText:INVALID_TEXT_DRAW) PlayerTextDrawDestroy(playerid, DQ_MessageTextDraw[playerid]);
    DQ_TitleTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DQ_MessageTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
    return 1;
}

static stock bool:DQ_CreateTextDraws(playerid)
{
    DQ_TitleTextDraw[playerid] = CreatePlayerTextDraw(playerid, 574.5, 116.0, "_");
    DQ_MessageTextDraw[playerid] = CreatePlayerTextDraw(playerid, 520.0, 131.0, "_");
    if (DQ_TitleTextDraw[playerid] == PlayerText:INVALID_TEXT_DRAW || DQ_MessageTextDraw[playerid] == PlayerText:INVALID_TEXT_DRAW)
{
        DQ_DestroyTextDraws(playerid);
        return false;
    }
    PlayerTextDrawLetterSize(playerid, DQ_TitleTextDraw[playerid], 0.23, 1.299);
    PlayerTextDrawTextSize(playerid, DQ_TitleTextDraw[playerid], 0.0, 109.0);
    PlayerTextDrawAlignment(playerid, DQ_TitleTextDraw[playerid], 2);
    PlayerTextDrawUseBox(playerid, DQ_TitleTextDraw[playerid], true);
    PlayerTextDrawSetShadow(playerid, DQ_TitleTextDraw[playerid], 0);
    PlayerTextDrawSetOutline(playerid, DQ_TitleTextDraw[playerid], 0);
    PlayerTextDrawFont(playerid, DQ_TitleTextDraw[playerid], 1);
    PlayerTextDrawSetProportional(playerid, DQ_TitleTextDraw[playerid], true);
    PlayerTextDrawLetterSize(playerid, DQ_MessageTextDraw[playerid], 0.2, 1.199);
    PlayerTextDrawTextSize(playerid, DQ_MessageTextDraw[playerid], 629.0, 90.0);
    PlayerTextDrawAlignment(playerid, DQ_MessageTextDraw[playerid], 1);
    PlayerTextDrawUseBox(playerid, DQ_MessageTextDraw[playerid], true);
    PlayerTextDrawSetShadow(playerid, DQ_MessageTextDraw[playerid], 0);
    PlayerTextDrawSetOutline(playerid, DQ_MessageTextDraw[playerid], 0);
    PlayerTextDrawFont(playerid, DQ_MessageTextDraw[playerid], 1);
    PlayerTextDrawSetProportional(playerid, DQ_MessageTextDraw[playerid], true);
    return true;
}

forward DQ_Process(playerid);
public DQ_Process(playerid)
{
    if (!DQ_IsPlayerValid(playerid) || !IsPlayerConnected(playerid) || !list_valid(DQ_Queues[playerid])) return 0;
    DQ_Timers[playerid] = 0;
    if (DQ_Active[playerid] && list_size(DQ_Queues[playerid]) > 0)
{
        new expired[E_DQ_DATA];
        list_get_arr(DQ_Queues[playerid], 0, expired);
        DQ_DeleteItem(expired);
        list_remove(DQ_Queues[playerid], 0);
    }
    DQ_Active[playerid] = false;
    if (list_size(DQ_Queues[playerid]) == 0)
{
        PlayerTextDrawHide(playerid, DQ_TitleTextDraw[playerid]);
        PlayerTextDrawHide(playerid, DQ_MessageTextDraw[playerid]);
        return 1;
    }
    new item[E_DQ_DATA], title[512], message[2048];
    list_get_arr(DQ_Queues[playerid], 0, item);
    str_get(item[DQ_TITLE], title, sizeof title);
    str_get(item[DQ_MESSAGE], message, sizeof message);
    PlayerTextDrawSetString(playerid, DQ_TitleTextDraw[playerid], title);
    PlayerTextDrawSetString(playerid, DQ_MessageTextDraw[playerid], message);
    DQ_PlayerTextDrawBoxColour(playerid, DQ_TitleTextDraw[playerid], item[DQ_TITLE_BACKGROUND]);
    DQ_PlayerTextDrawColour(playerid, DQ_TitleTextDraw[playerid], item[DQ_TITLE_COLOUR]);
    DQ_PlayerTextDrawBoxColour(playerid, DQ_MessageTextDraw[playerid], item[DQ_MESSAGE_BACKGROUND]);
    DQ_PlayerTextDrawColour(playerid, DQ_MessageTextDraw[playerid], item[DQ_MESSAGE_COLOUR]);
    PlayerTextDrawShow(playerid, DQ_MessageTextDraw[playerid]);
    PlayerTextDrawShow(playerid, DQ_TitleTextDraw[playerid]);
    if (item[DQ_SOUND_ID] != 0) PlayerPlaySound(playerid, item[DQ_SOUND_ID], 0.0, 0.0, 0.0);
    DQ_Active[playerid] = true;
    DQ_Timers[playerid] = SetTimerEx("DQ_Process", item[DQ_DISPLAY_TIME], false, "i", playerid);
    return 1;
}

stock DQ_AddNotification(playerid, const title[], const message[], display_time = 3000, soundid = 1083, title_bgcol = 877675007, title_col = -1, message_bgcol = 150, message_col = -1, bool:instant = false)
{
    if (!DQ_IsPlayerValid(playerid) || !IsPlayerConnected(playerid) || display_time <= 0) return DQ_INVALID_NOTIFICATION_ID;
    if (!list_valid(DQ_Queues[playerid])) DQ_Queues[playerid] = list_new();
    if (!list_valid(DQ_Queues[playerid])) return DQ_INVALID_NOTIFICATION_ID;
    new item[E_DQ_DATA], storedTitle[512], storedMessage[2048];
    for (new index, count = list_size(DQ_Queues[playerid]); index < count; index++)
{
        list_get_arr(DQ_Queues[playerid], index, item);
        str_get(item[DQ_TITLE], storedTitle, sizeof storedTitle);
        str_get(item[DQ_MESSAGE], storedMessage, sizeof storedMessage);
        if (!strcmp(storedTitle, title) && !strcmp(storedMessage, message))
{
            item[DQ_DISPLAY_TIME] = display_time;
            item[DQ_SOUND_ID] = soundid;
            item[DQ_TITLE_BACKGROUND] = title_bgcol;
            item[DQ_TITLE_COLOUR] = title_col;
            item[DQ_MESSAGE_BACKGROUND] = message_bgcol;
            item[DQ_MESSAGE_COLOUR] = message_col;
            list_set_arr(DQ_Queues[playerid], index, item);
            if (instant && index > 0)
{
                list_remove(DQ_Queues[playerid], index);
                list_add_arr(DQ_Queues[playerid], item, 0);
                if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
                DQ_Timers[playerid] = 0;
                DQ_Active[playerid] = false;
                DQ_Timers[playerid] = SetTimerEx("DQ_Process", 1, false, "i", playerid);
                return 0;
            }
            if (index == 0 && DQ_Active[playerid])
{
                if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
                DQ_Timers[playerid] = SetTimerEx("DQ_Process", display_time, false, "i", playerid);
            }
            return index;
        }
    }
    item[DQ_TITLE] = str_acquire(str_new(title));
    item[DQ_MESSAGE] = str_acquire(str_new(message));
    if (!str_valid(item[DQ_TITLE]) || !str_valid(item[DQ_MESSAGE]))
{
        DQ_DeleteItem(item);
        return DQ_INVALID_NOTIFICATION_ID;
    }
    item[DQ_DISPLAY_TIME] = display_time;
    item[DQ_SOUND_ID] = soundid;
    item[DQ_TITLE_BACKGROUND] = title_bgcol;
    item[DQ_TITLE_COLOUR] = title_col;
    item[DQ_MESSAGE_BACKGROUND] = message_bgcol;
    item[DQ_MESSAGE_COLOUR] = message_col;
    new notificationid;
    if (instant)
{
        notificationid = list_add_arr(DQ_Queues[playerid], item, 0);
    } else {
        notificationid = list_add_arr(DQ_Queues[playerid], item);
    }
    if (notificationid < 0)
{
        DQ_DeleteItem(item);
        return DQ_INVALID_NOTIFICATION_ID;
    }
    if (instant && DQ_Active[playerid])
{
        if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
        DQ_Timers[playerid] = 0;
        DQ_Active[playerid] = false;
        DQ_Timers[playerid] = SetTimerEx("DQ_Process", 1, false, "i", playerid);
    } else if (!DQ_Active[playerid] && !DQ_Timers[playerid])
{
        DQ_Timers[playerid] = SetTimerEx("DQ_Process", 1, false, "i", playerid);
    }
    return notificationid;
}

stock DQ_AddInstantNotification(playerid, const title[], const message[], display_time = 3000, soundid = 1083, title_bgcol = 877675007, title_col = -1, message_bgcol = 150, message_col = -1)
{
    return DQ_AddNotification(playerid, title, message, display_time, soundid, title_bgcol, title_col, message_bgcol, message_col, true);
}

stock DQ_GetQueueSize(playerid)
{
    return DQ_IsPlayerValid(playerid) && list_valid(DQ_Queues[playerid]) ? list_size(DQ_Queues[playerid]) : 0;
}

stock DQ_ClearNotifications(playerid)
{
    if (!DQ_IsPlayerValid(playerid)) return 0;
    if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
    DQ_Timers[playerid] = 0;
    DQ_Active[playerid] = false;
    if (list_valid(DQ_Queues[playerid])) DQ_ClearQueue(playerid);
    if (IsPlayerConnected(playerid))
{
        PlayerTextDrawHide(playerid, DQ_TitleTextDraw[playerid]);
        PlayerTextDrawHide(playerid, DQ_MessageTextDraw[playerid]);
    }
    return 1;
}

forward DQ_OnPlayerConnect(playerid);
public DQ_OnPlayerConnect(playerid)
{
    if (list_valid(DQ_Queues[playerid]))
{
        DQ_ClearQueue(playerid);
        list_delete(DQ_Queues[playerid]);
    }
    DQ_Queues[playerid] = list_new();
    DQ_Timers[playerid] = 0;
    DQ_Active[playerid] = false;
    DQ_TitleTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DQ_MessageTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
    DQ_CreateTextDraws(playerid);
    return false;
}

forward DQ_OnPlayerDisconnect(playerid, reason);
public DQ_OnPlayerDisconnect(playerid, reason)
{
    if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
    DQ_Timers[playerid] = 0;
    DQ_Active[playerid] = false;
    if (list_valid(DQ_Queues[playerid]))
{
        DQ_ClearQueue(playerid);
        list_delete(DQ_Queues[playerid]);
        DQ_Queues[playerid] = INVALID_LIST;
    }
    DQ_DestroyTextDraws(playerid);
    return false;
}

forward public _pp@on_init@0DQ();
public _pp@on_init@0DQ()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
{
        DQ_Queues[playerid] = INVALID_LIST;
        DQ_Timers[playerid] = 0;
        DQ_Active[playerid] = false;
        DQ_TitleTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
        DQ_MessageTextDraw[playerid] = PlayerText:INVALID_TEXT_DRAW;
    }
    pawn_register_callback("OnPlayerConnect", "DQ_OnPlayerConnect");
    pawn_register_callback("OnPlayerDisconnect", "DQ_OnPlayerDisconnect", handler_add_first);
}

forward public _pp@on_exit@0DQ();
public _pp@on_exit@0DQ()
{
    for (new playerid; playerid < MAX_PLAYERS; playerid++)
{
        if (DQ_Timers[playerid]) KillTimer(DQ_Timers[playerid]);
        if (list_valid(DQ_Queues[playerid]))
{
            DQ_ClearQueue(playerid);
            list_delete(DQ_Queues[playerid]);
            DQ_Queues[playerid] = INVALID_LIST;
        }
    }
}
