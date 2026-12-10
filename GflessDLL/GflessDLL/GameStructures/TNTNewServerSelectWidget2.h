#pragma once
#include "TLBSWidget.h"
#include "TEWGraphicButtonWidget.h"
#include <optional>
#include <string>
#include <cstdint>

class TNTNewServerSelectWidget2 : public TLBSWidget
{
public:
	static TNTNewServerSelectWidget2* getInstance();

	void selectLanguage(int lang);

	void selectServer(int server);

	void selectChannel(int channel);

    std::optional<int32_t> findIndexOfServer(std::string serverName);

protected:
    char pad_0024[88]; //0x0024
    class TEWGraphicButtonWidget* selectLanguageButton; //0x007C
    char pad_0080[132]; //0x0080
    class TEWListView* serverListView; //0x0104
    char pad_0108[4]; //0x0108
    class TEWGraphicButtonWidget* selectServerButton; //0x010C
    class TEWGraphicButtonWidget* selectChannelButton; //0x0110
    char pad_0114[344]; //0x0114
}; //Size: 0x026C
static_assert(sizeof(TNTNewServerSelectWidget2) == 0x26C, "Incorrect size for TNTNewSeverSelectWidget2");
