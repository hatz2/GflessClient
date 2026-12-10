#include "TNTNewServerSelectWidget2.h"
#include "../PatternScanner.h"
#include "ServerName.h"
#include "TEWGraphicButtonWidget.h"

namespace {

using Address = std::uintptr_t;

// The current client stores each list view separately from its click button.
constexpr Address languageListOffset = 0x78;
constexpr Address serverListOffset = 0x104;
constexpr Address channelListOffset = 0x108;
constexpr Address languageButtonOffset = 0x7c;
constexpr Address serverButtonOffset = 0x10c;
constexpr Address channelButtonOffset = 0x110;

// Delphi TEWListView and TStringList field offsets in the 32-bit client.
constexpr Address widgetVisibleOffset = 0x18;
constexpr Address listViewStringsOffset = 0x98;
constexpr Address stringListEntriesOffset = 0x10;
constexpr Address stringListCountOffset = 0x14;
constexpr Address stringListEntrySize = 8;
constexpr Address stringLengthOffset = 4;
constexpr Address vtableClassNameOffset = 44;
constexpr int maxListRows = 64;
constexpr std::size_t maxLabelLength = 256;

template <typename T>
T readGameValue(Address address)
{
	T value = {};
	return ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(address),
	                         &value, sizeof(value), nullptr) ? value : T{};
}

bool hasClass(Address object, std::string_view expected)
{
	const auto vtable = readGameValue<Address>(object);
	if (vtable < vtableClassNameOffset)
		return false;

	const auto name = readGameValue<Address>(vtable - vtableClassNameOffset);
	if (readGameValue<BYTE>(name) != expected.size())
		return false;

	char className[32];
	return expected.size() <= sizeof(className) &&
	       ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(name + 1),
	                         className, expected.size(), nullptr) &&
	       std::string_view(className, expected.size()) == expected;
}

Address getVisibleStrings(Address listView)
{
	if (!hasClass(listView, "TEWListView") ||
	    readGameValue<BYTE>(listView + widgetVisibleOffset) != 1)
		return 0;

	const auto strings = readGameValue<Address>(listView + listViewStringsOffset);
	return hasClass(strings, "TStringList") ? strings : 0;
}

int rowCount(Address strings)
{
	const auto count = readGameValue<int>(strings + stringListCountOffset);
	return count > 0 && count <= maxListRows ? count : 0;
}

std::vector<std::string> getRows(Address strings)
{
	const auto entries = readGameValue<Address>(strings + stringListEntriesOffset);
	const auto count = rowCount(strings);
	if (!entries || !count)
		return {};

	std::vector<std::string> rows(count);
	for (int index = 0; index < count; ++index) {
		const auto text = readGameValue<Address>(entries + index * stringListEntrySize);
		if (!text)
			return {};
		const auto length = readGameValue<DWORD>(text - stringLengthOffset);
		if (!length || length > maxLabelLength)
			return {};
		rows[index].resize(length);
		if (!ReadProcessMemory(GetCurrentProcess(), reinterpret_cast<const void*>(text),
		                       rows[index].data(), length, nullptr))
			return {};
	}

	if (readGameValue<Address>(strings + stringListEntriesOffset) != entries ||
	    rowCount(strings) != count)
		return {};
	return rows;
}

bool clickButton(Address address, int row)
{
	if (row < 0 || !hasClass(address, "TEWGraphicButtonWidget"))
		return false;

	auto* button = reinterpret_cast<TEWGraphicButtonWidget*>(address);
	button->setSelectedIndex(row);
	button->click();
	return true;
}

// These fields held the buttons directly in the older login screen.
constexpr Address legacyLanguageButtonOffset = 0x74;
constexpr Address legacyServerButtonOffset = 0x104;
constexpr Address legacyChannelButtonOffset = 0x108;

bool selectListRow(Address widget, Address listOffset, Address buttonOffset, Address legacyOffset, int row)
{
	const auto listView = readGameValue<Address>(widget + listOffset);
	if (hasClass(listView, "TEWListView")) {
		const auto strings = getVisibleStrings(listView);
		return strings && row < rowCount(strings) &&
		       clickButton(readGameValue<Address>(widget + buttonOffset), row);
	}
	return clickButton(readGameValue<Address>(widget + legacyOffset), row);
}

} // namespace

TNTNewServerSelectWidget2* TNTNewServerSelectWidget2::getInstance()
{
	static DWORD patternAddress = PatternScan(
		"\xa1\x00\x00\x00\x00\x8b\x00\xc6\x40\x00\x00\xa1\x00\x00\x00\x00\xc7\x00",
		"x????xxxx??x????xx",
		1
	);

	auto address = readGameValue<Address>(patternAddress);
	address = readGameValue<Address>(address);
	address = readGameValue<Address>(address);
	address = readGameValue<Address>(address + 0x28);
	return hasClass(address, "TNTNewServerSelectWidget2")
		? reinterpret_cast<TNTNewServerSelectWidget2*>(address) : nullptr;
}

bool TNTNewServerSelectWidget2::selectLanguage(int lang)
{
	return selectListRow(reinterpret_cast<Address>(this), languageListOffset,
	                     languageButtonOffset, legacyLanguageButtonOffset, lang);
}

bool TNTNewServerSelectWidget2::selectServer(std::string_view server)
{
	const auto widget = reinterpret_cast<Address>(this);
	if (server.size() == 1 && server.front() >= '0' && server.front() <= '3')
		return selectListRow(widget, serverListOffset, serverButtonOffset,
		                     legacyServerButtonOffset, server.front() - '0');

	const auto listView = readGameValue<Address>(widget + serverListOffset);
	const auto strings = getVisibleStrings(listView);
	if (!strings)
		return false;

	const int row = ServerName::findUniqueRow(getRows(strings), server);
	return clickButton(readGameValue<Address>(widget + serverButtonOffset), row);
}

bool TNTNewServerSelectWidget2::selectChannel(int channel)
{
	return selectListRow(reinterpret_cast<Address>(this), channelListOffset,
	                     channelButtonOffset, legacyChannelButtonOffset, channel);
}
