#include <windows.h>
#include <rpc.h>
#include "control_h.h"

#pragma comment(lib, "Rpcrt4.lib")

// Реализация RPC-метода — вызывается клиентом (TrayApp)
void RpcStopService(handle_t /*hBinding*/)
{
    // Останавливаем RPC-сервер — ServiceMain разблокируется
    RpcMgmtStopServerListening(nullptr);
}

void StartRpcServer()
{
    RpcServerUseProtseqEpA(
        (RPC_CSTR)"ncalrpc",
        RPC_C_PROTSEQ_MAX_REQS_DEFAULT,
        (RPC_CSTR)"TrayServiceRpc",
        nullptr
    );

    RpcServerRegisterIf(
        TrayControl_v1_0_s_ifspec,
        nullptr,
        nullptr
    );

    // Блокирует до вызова RpcMgmtStopServerListening
    RpcServerListen(1, RPC_C_LISTEN_MAX_CALLS_DEFAULT, FALSE);
}

void StopRpcServer()
{
    RpcMgmtStopServerListening(nullptr);
}

// Обязательные заглушки для RPC runtime
void* __RPC_USER MIDL_user_allocate(size_t size)
{
    return malloc(size);
}

void __RPC_USER MIDL_user_free(void* ptr)
{
    free(ptr);
}