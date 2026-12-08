#include <a_samp>
#include <dq-notification>

main() {}

public OnPlayerConnect(playerid)
{
    SendClientMessage(playerid, -1, "/notify, /instant, /queue, /clear");
    return 1;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/notify", true))
    {
        DQ_AddNotification(playerid, "Welcome", "This message may contain spaces.", 3000, 1083, 0x34506FFF, 0xFFFFFFFF, 0x00000096, 0xFFFFFFFF);
        DQ_AddNotification(playerid, "Dynamic queue", "Notifications are shown in order.", 3000, 1083, 0x4A316FFF, 0xFFFFFFFF, 0x00000096, 0xFFFFFFFF);
        return 1;
    }
    if (!strcmp(cmdtext, "/instant", true))
    {
        DQ_AddInstantNotification(playerid, "Instant override", "This appears now, then the interrupted notification resumes.", 3000, 1085, 0x8A2424FF, 0xFFFFFFFF, 0x000000C0, 0xFFFFFFFF);
        return 1;
    }
    if (!strcmp(cmdtext, "/queue", true))
    {
        new message[64];
        format(message, sizeof message, "Queued notifications: %d", DQ_GetQueueSize(playerid));
        SendClientMessage(playerid, -1, message);
        return 1;
    }
    if (!strcmp(cmdtext, "/clear", true))
    {
        DQ_ClearNotifications(playerid);
        return 1;
    }
    return 0;
}

public OnPlayerDisconnect(playerid, reason)
{
    return 1;
}
