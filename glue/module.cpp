#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>
extern "C" {
#include <runtime.h>
#include <runtime_ext.h>
#include <wifi.h>
#include <bluetooth.h>
};

#include "NimBLEDevice.h"
#include "NimBLEClient.h"
#include "NimBLEScan.h"
#include "NimBLEServer.h"
#include "NimBLEAddress.h"
#include "NimBLEUUID.h"
#include "NimBLEAdvertisedDevice.h"
#include "NimBLERemoteService.h"
#include "NimBLERemoteCharacteristic.h"
#include "NimBLERemoteValueAttribute.h"
#include "NimBLEAttValue.h"
#include "NimBLEUtils.h"
#include "NimBLEConnInfo.h"

#include "CameraList.h"

using namespace Furble;

struct ModulePriv {
	int x;
};

static int init(struct PakModule *mod) {
	pak_debug_log(mod, "Hello from furble module");
	mod->priv = static_cast<struct ModulePriv *>(calloc(sizeof(struct ModulePriv), 1));
	pak_rt_set_screen_supported(mod, PAK_SCREEN_DASHBOARD, 1);
	pak_rt_set_screen_supported(mod, PAK_SCREEN_FILE_GALLERY, 1);
	pak_rt_set_screen_supported(mod, PAK_SCREEN_FILE_VIEWER, 1);
	pak_rt_set_tick_interval(mod, 1000 * 100);
	return 0;
}

static int on_free(struct PakModule *mod) {
	return 0;
}

static int on_try_connect_bluetoth(struct PakModule *mod, struct PakBtDevice *dev, struct PakSavedConnection *saved, int job) {
	NimBLEAdvertisedDevice nimbleDevice = NimBLEAdvertisedDevice(mod->bt, dev);
	CameraList::match(&nimbleDevice);
	return 0;
}

static int on_run_test(struct PakModule *mod, int job) {
	pak_global_log("Hello");

	struct PakBtDevice x = {};

	on_try_connect_bluetoth(mod, &x, NULL, 0);
	
	return 0;
}

static int on_idle_tick(struct PakModule *mod, unsigned int us_since_last_tick) {
	return 0;
}

static int on_disconnect(struct PakModule *mod) {
	return 0;
}

static int on_switch_screen(struct PakModule *mod, int old_screen, int new_screen, int job) {
	return 0;
}

static int on_custom_command(struct PakModule *mod, int job, int argc, const char * const *argv) {
	return 0;
}

static int on_prop_changed(struct PakModule *mod, int job, struct PakWidget *prop) {
	return 0;
}

extern "C" int get_module(struct PakModule *mod) {
	mod->init = init;
	mod->free = on_free;
	mod->on_try_connect_bluetooth = on_try_connect_bluetoth;
	mod->on_idle_tick = on_idle_tick;
	mod->on_disconnect = on_disconnect;
	mod->on_switch_screen = on_switch_screen;
	mod->on_custom_command = on_custom_command;
	mod->on_setting_changed = on_prop_changed;
	mod->on_run_test = on_run_test;
	return 0;
}
