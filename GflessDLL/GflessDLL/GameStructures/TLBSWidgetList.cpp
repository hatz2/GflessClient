#include "TLBSWidgetList.h"

TLBSWidget* TLBSWidgetList::get(uint32_t i) const
{
	if (i < 0 || i >= size)
		return nullptr;

	return elements[i];
}
