namespace th128 { struct ComInterfaceHolder; ComInterfaceHolder *DeleteComInterfaceHolder(ComInterfaceHolder *holder); }
extern "C" void __stdcall ComHolderReleaseProbe(th128::ComInterfaceHolder *a, th128::ComInterfaceHolder *b)
{
    th128::DeleteComInterfaceHolder(a);
    th128::DeleteComInterfaceHolder(b);
}
