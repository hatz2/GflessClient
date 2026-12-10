#pragma once
#include "TLBSWidget.h"
#include <string_view>

class TNTNewServerSelectWidget2 : public TLBSWidget
{
public:
	static TNTNewServerSelectWidget2* getInstance();

	bool selectLanguage(int lang);

	bool selectServer(std::string_view server);

	bool selectChannel(int channel);

protected:
	char pad_0024[584]; //0x0024
}; //Size: 0x026C
static_assert(sizeof(TNTNewServerSelectWidget2) == 0x26C);
