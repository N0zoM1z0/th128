#include "PbgResourceFile.hpp"
#include <stdlib.h>
#include <string.h>
namespace Pbg {
unsigned char ResourceFile::Open(const char *filename, const char *)
{
    Close();
    HRSRC resource = FindResourceA(NULL, filename, (LPCSTR)10);
    if (resource != NULL)
    {
        HGLOBAL handle = LoadResource(NULL, resource);
        if (handle != NULL)
        {
            void *bytes = LockResource(handle);
            if (bytes == NULL)
            {
                FreeResource((HGLOBAL)bytes);
                Close();
                return 1;
            }
            DWORD resourceSize = SizeofResource(NULL, resource);
            size = resourceSize;
            data = (unsigned char *)malloc(resourceSize);
            if (data != NULL)
            {
                memcpy(data, bytes, resourceSize);
                cursor = data;
                FreeResource(handle);
                return 1;
            }
        }
    }
    Close();
    return 1;
}
}
