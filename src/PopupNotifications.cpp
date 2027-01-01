#include "PopupNotifications.hpp"
#include "CardActivityViews.hpp"
#include "AnmHelpers.hpp"

// Creating through a named local makes the caller read the returned id from its
// stack slot, as the target does at every site.
static __forceinline void CreateInto(AnmId &slot, AnmResource *source, int script)
{
    const AnmId id = source->CreateVmByScript(script, 0, 23, 0);
    slot = id;
}

__forceinline void PopupNotifications::ShowMarker()
{
    markerActive = 1;
    CreateInto(this->marker, resource, 0x50);
}

__forceinline void PopupNotifications::ShowSeparators(int value)
{
    AnmHelpers::DeleteVmByIdPtr(&millionSeparator);
    if (value >= 1000000)
    {
        const AnmId id = CardAsciiResource()->CreateVmByScript(17, 0, 23, 0);
        AnmManager *const manager = g_AnmManager;
        millionSeparator = id;
        AnmVm *vm = manager->GetVmById(id);
        if (vm != 0)
            vm->BindAnmFile(vm->resource, 0xFD);
    }
    AnmHelpers::DeleteVmByIdPtr(&thousandSeparator);
    if (value >= 1000)
    {
        const AnmId id = CardAsciiResource()->CreateVmByScript(18, 0, 23, 0);
        AnmManager *const manager = g_AnmManager;
        thousandSeparator = id;
        AnmVm *vm = manager->GetVmById(id);
        if (vm != 0)
            vm->BindAnmFile(vm->resource, 0xFD);
    }
}

__forceinline void PopupNotifications::ShowDigits(int value)
{
    int remaining = value;
    int started = 0;
    int divisor = 10000000;
    for (int i = 0; i < 8; ++i)
    {
        AnmHelpers::DeleteVmByIdPtr(&digits[i]);
        CreateInto(digits[i], CardAsciiResource(), i + 9);
        const int digit = remaining / divisor;
        const int rest = remaining % divisor;
        if (digit != 0)
            started = 1;
        AnmVm *vm = g_AnmManager->GetVmById(digits[i]);
        if (vm != 0)
            vm->BindAnmFile(vm->resource, digit + 0xF3);
        if (started == 0)
            AnmHelpers::ClearVisibleBitByIdPtr(&digits[i]);
        else
            AnmHelpers::SetVisibleBitByIdPtr(&digits[i]);
        remaining = rest;
        divisor /= 10;
    }
}

namespace {
// In the numeric cases, keep the factory output separate from the marker slot
// until publication. The target publishes the ID before restoring ESI.
struct PendingPopupMarker {
    AnmId &destination;
    AnmId id;

    __forceinline explicit PendingPopupMarker(PopupNotifications &popup) : destination(popup.marker)
    {
        popup.markerActive = 1;
        const AnmId created = popup.resource->CreateVmByScript(0x50, 0, 23, 0);
        id = created;
    }

    __forceinline void Commit() const
    {
        destination = id;
    }
};
}

void PopupNotifications::Show(int type, int kind, int value)
{
    switch (type)
    {
    case 0: {
        AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
        CreateInto(primaryLabel, resource, 0x2D);
        ShowDigits(value);
        ShowSeparators(value);
        const PendingPopupMarker pending(*this);
        pending.Commit();
        return;
    }
    case 1:
        AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
        CreateInto(primaryLabel, resource, 0x2E);
        ShowMarker();
        return;
    case 2:
        AnmHelpers::DeleteVmByIdPtr(&secondaryLabel);
        CreateInto(secondaryLabel, resource, 0x2F);
        return;
    case 3:
        AnmHelpers::DeleteVmByIdPtr(&secondaryLabel);
        CreateInto(secondaryLabel, resource, 0x30);
        return;
    case 4:
        AnmHelpers::DeleteVmByIdPtr(&secondaryLabel);
        CreateInto(secondaryLabel, resource, 0x31);
        return;
    case 5:
        return;
    case 6:
        AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
        CreateInto(primaryLabel, resource, 0x32);
        return;
    case 7:
    case 8: {
        AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
        CreateInto(primaryLabel, resource, (kind != 7) + 0xAA);
        ShowDigits(value);
        ShowSeparators(value);
        const PendingPopupMarker pending(*this);
        pending.Commit();
        return;
    }
    case 9:
        AnmHelpers::DeleteVmByIdPtr(&primaryLabel);
        CreateInto(primaryLabel, resource, 0xAC);
        ShowMarker();
        return;
    default:
        __assume(0);
    }
}
