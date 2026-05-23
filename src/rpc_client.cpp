#include <windows.h>
#include <rpc.h>
#include "control_h.h"

#pragma comment(lib, "Rpcrt4.lib")

void StopTrayService()
{
    RPC_STATUS status;
    RPC_CSTR stringBinding = nullptr;

    status = RpcStringBindingComposeA(
        nullptr,
        (RPC_CSTR)"ncalrpc",
        nullptr,
        (RPC_CSTR)"TrayServiceRpc",
        nullptr,
        &stringBinding
    );

    if (status != RPC_S_OK)
        return;

    RPC_BINDING_HANDLE binding = nullptr;
    status = RpcBindingFromStringBindingA(stringBinding, &binding);
    RpcStringFreeA(&stringBinding);

    if (status != RPC_S_OK)
        return;

    RpcTryExcept
    {
        RpcStopService(binding);
    }
    RpcExcept(EXCEPTION_EXECUTE_HANDLER)
    {
    }
    RpcEndExcept

    RpcBindingFree(&binding);
}

void* __RPC_USER MIDL_user_allocate(size_t size)
{
    return malloc(size);
}

void __RPC_USER MIDL_user_free(void* ptr)
{
    free(ptr);
}