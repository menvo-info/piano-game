#include "pn_game_data.h"

static const uint16_t pn_key_freq[PN_NUM_KEYS] = {392, 440, 494, 523, 587, 659};
static const char pn_key_name[PN_NUM_KEYS][sizeof("SOL")] = {
	"SO", "LA", "SI", "DO", "RE", "MI"
};

uint16_t pn_game_key_frequency(uint8_t lane) {
	return pn_key_freq[lane];
}

const char* pn_game_key_name(uint8_t lane) {
	return pn_key_name[lane];
}
