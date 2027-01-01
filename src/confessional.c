#include "confessional.h"
#include "diary.h"
#include "menu.h"

const char *confessional_text_for_action(int action_id)
{
    if (action_id != CONFESSIONAL_STRING_ID)
        return NULL;
    return menu_get_string(CONFESSIONAL_STRING_ID);
}

bool confessional_record(int participant_id, int day, int hour, int mood)
{
    if (participant_id < 0 || participant_id >= 12 || day < 0 ||
        hour < 0 || hour > 23)
        return false;
    const char *text = confessional_text_for_action(CONFESSIONAL_STRING_ID);
    if (text == NULL || text[0] == '\0')
        return false;
    return diary_add(participant_id, day, hour, mood, text);
}
