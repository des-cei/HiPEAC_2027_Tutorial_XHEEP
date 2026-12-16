/*
 * Licensed to the Apache Software Foundation (ASF) under one or more contributor license
 * agreements; licensed under the Apache License, Version 2.0.
 * TVM C runtime platform hooks for X-HEEP, adapted from
 * MATCH examples/targets/isolde_basic/config/tvm_runtime.c.
 * TVM kernel workspaces come from MATCH's statically planned arena (no malloc).
 * Also provides the TVMBackend* functions TVM's generated kernels call (normally in the TVM CRT
 * crt_backend_api.c, which uses assert(); X-HEEP's freestanding assert.h forbids it).
 */
#include <stdio.h>
#include <tvm/runtime/c_backend_api.h>
#include <tvm_runtime.h>

#ifdef __cplusplus
extern "C" {
#endif

void __attribute__((noreturn)) TVMPlatformAbort(tvm_crt_error_t error_code) {
    printf("[TVM] abort, error 0x%x\n", (unsigned)error_code);
    // X-HEEP exit: return from main is not possible here; spin so the simulation times out visibly
    while (1) {
    }
}

int TVMPlatformMemoryAllocate(size_t num_bytes, DLDevice dev, void** out_ptr) {
    (void)dev;
    *out_ptr = match_try_alloc_from_match_mem((int)num_bytes);
    if (*out_ptr == NULL) {
        printf("[TVM] workspace allocation of %u bytes failed\n", (unsigned)num_bytes);
        return 1;
    }
    return 0;
}

int TVMPlatformMemoryFree(void* ptr, DLDevice dev) {
    (void)dev;
    match_try_free_from_match_mem(ptr);
    return 0;
}

void TVMLogf(const char* msg, ...) { (void)msg; }

void* TVMBackendAllocWorkspace(int device_type, int device_id, uint64_t nbytes, int dtype_code_hint,
                               int dtype_bits_hint) {
    (void)dtype_code_hint;
    (void)dtype_bits_hint;
    void* ptr = NULL;
    DLDevice dev = {(DLDeviceType)device_type, device_id};
    if (nbytes == 0 || TVMPlatformMemoryAllocate((size_t)nbytes, dev, &ptr) != 0) TVMPlatformAbort(kTvmErrorPlatformNoMemory);
    return ptr;
}

int TVMBackendFreeWorkspace(int device_type, int device_id, void* ptr) {
    DLDevice dev = {(DLDeviceType)device_type, device_id};
    return TVMPlatformMemoryFree(ptr, dev);
}

int TVMBackendParallelLaunch(FTVMParallelLambda flambda, void* cdata, int num_task) {
    (void)num_task;
    TVMParallelGroupEnv env;
    env.num_task = 1;
    flambda(0, &env, cdata);
    return 0;
}

TVM_DLL int TVMFuncRegisterGlobal(const char* name, TVMFunctionHandle f, int override) {
    (void)name;
    (void)f;
    (void)override;
    return 0;
}

#ifdef __cplusplus
}
#endif
