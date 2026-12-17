#include <assert.h>

#include <napi.h>
#include "helpers.h"

static int finalize_calls = 0;

static void
on_call(napi_env env, napi_value function, void *context, void *data) {}

static void
on_finalize(napi_env env, void *data, void *finalize_hint) {
  finalize_calls++;

  assert((intptr_t) data == 42);
  assert((intptr_t) finalize_hint == 1337);
}

int
main() {
  int e;

  napi_env env = napi_setup_env();

  napi_threadsafe_function function;
  void *context;

  for (int with_finalizer = 0; with_finalizer < 2; with_finalizer++) {
    e = napi_create_threadsafe_function(env, NULL, NULL, NULL, 0, 1, (void *) 42, with_finalizer ? on_finalize : NULL, (void *) 1337, on_call, &function);
    assert(e == 0);

    e = napi_get_threadsafe_function_context(function, &context);
    assert(e == 0);
    assert((intptr_t) context == 1337);

    e = napi_release_threadsafe_function(function, napi_tsfn_release);
    assert(e == 0);

    napi_run_env();

    assert(finalize_calls == with_finalizer);
  }

  napi_teardown_env();
}
