/*
 * Licensed to the Apache Software Foundation (ASF) under one or more contributor license
 * agreements; licensed under the Apache License, Version 2.0.
 * TVM C runtime platform hooks for X-HEEP (bare metal, no malloc), adapted from
 * MATCH examples/targets/isolde_basic/config/tvm_runtime.h.
 */
#ifndef XHEEP_TVM_RUNTIME_H
#define XHEEP_TVM_RUNTIME_H
#include <stdarg.h>
#include <stddef.h>
#include <tvm/runtime/c_runtime_api.h>
#include <tvm/runtime/crt/stack_allocator.h>
#include <match/memory.h>

#ifdef __cplusplus
extern "C" {
#endif

void __attribute__((noreturn)) TVMPlatformAbort(tvm_crt_error_t error_code);
int TVMPlatformMemoryAllocate(size_t num_bytes, DLDevice dev, void** out_ptr);
int TVMPlatformMemoryFree(void* ptr, DLDevice dev);
void TVMLogf(const char* msg, ...);
TVM_DLL int TVMFuncRegisterGlobal(const char* name, TVMFunctionHandle f, int override);

#ifdef __cplusplus
}
#endif
#endif  // XHEEP_TVM_RUNTIME_H
