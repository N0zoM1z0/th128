#include <windows.h>
#include <new>

namespace th128 {
// Single COM-interface holder (the sound effect preload code's buffer slot).
struct ComInterfaceHolder
{
    IUnknown *object;                   // +0x00

    ~ComInterfaceHolder()
    {
        if (object != NULL) {
            object->Release();
            object = NULL;
        }
    }
};

// 0x00457A10: release the held interface and free the holder.
ComInterfaceHolder *DeleteComInterfaceHolder(ComInterfaceHolder *holder)
{
    holder->~ComInterfaceHolder();
    ::operator delete(holder);
    return holder;
}
}
