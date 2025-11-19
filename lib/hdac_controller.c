#include "wrapper.h"
#include <sound/core.h>

#define snd_hdac_bus_send_cmd	__dontuse_snd_hdac_bus_send_cmd
#define snd_hdac_bus_get_response	__dontuse_snd_hdac_bus_get_response

#include "../dist/sound/hda/core/controller.c"
