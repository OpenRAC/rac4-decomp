    SearchInfo *info = owner->info;
    s32 i, remaining;
    SearchPlayer *player;
    SearchObject *object;
    s16 *cursor;
    SearchEntry *entry;

    for (i = 0, player = searchPlayers()[0]; i < 10; player = searchPlayers()[++i]) {
        if (player && searchObject(owner, player->object))
            return 1;
    }
    for (i = 0; i < 4; i++) {
        object = ((SearchWorld *)func_0047D4E8())->objects[i];
        if (object && searchObject(owner, object))
            return 1;
    }
    if (info->group >= 0) {
        /* A group cursor points into the tag stream. Bit 15 marks the last tag. */
        cursor = searchGroups()[info->group];
        while ((info->group & 255) != 255 && info->group <= searchLimit() && cursor &&
               (cursor[-1] >= 0 || cursor == searchGroups()[info->group])) {
            object = (SearchObject *)(searchObjects() + (*cursor & 0x7FFF) * 256);
            if (!object)
                break;
            if (searchObject(owner, object))
                return 1;
            cursor++;
        }
    }
    if (info->id >= 0 && info->index >= 0) {
        func_L01_005A1370(info->index);
        entry = searchEntries() + info->index * 28;
        for (remaining = entry->count; remaining > 0; remaining--, entry++) {
            if (entry->item->id == info->id) {
                func_0047C378(entry->item->position, info->index);
                return 1;
            }
        }
    }
    return 0;
