#ifndef PERSE_MISSIONCTRL_EFUSEMETA_H
#define PERSE_MISSIONCTRL_EFUSEMETA_H

#include <cstdint>
#include <esp_efuse.h>

class EfuseMeta {
public:
	static bool check();
	static bool write();
	static void log();

	static bool readPID(uint16_t& pid);
	static bool readRev(uint8_t& rev);

	static uint16_t getHardcodedPID();
	static uint16_t getHardcodedRev();

private:
#ifdef CTRL_TYPE_MISSIONCTRL
	static constexpr uint16_t PID = 0x0001;
	static constexpr uint8_t HWRevision = 1;
#elifdef CTRL_TYPE_BASIC
	static constexpr uint16_t PID = 0x0002;
	static constexpr uint8_t HWRevision = 0;
#endif

	static constexpr esp_efuse_desc_t PIDBlock = { EFUSE_BLK3, 16, 16 };
	static constexpr const esp_efuse_desc_t* PID_Blob[] = { &PIDBlock, nullptr };
	static constexpr esp_efuse_desc_t RevBlock = { EFUSE_BLK3, 32, 8 };
	static constexpr const esp_efuse_desc_t* Rev_Blob[] = { &RevBlock, nullptr };
};

#endif //PERSE_MISSIONCTRL_EFUSEMETA_H
