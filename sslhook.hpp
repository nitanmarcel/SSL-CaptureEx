#include <openssl/ssl.h>
#include <dobby.h>
#include "processor.hpp"

#define pac_strip(symbol)
#if defined(__APPLE__) && __arm64e__
#if __has_feature(ptrauth_calls)
#define pac_strip(symbol)
//#define pac_strip(symbol) *(void **)&symbol = (void *)ptrauth_sign_unauthenticated((void *)symbol, ptrauth_key_asia, 0)
#endif
#endif

#define install_hook(name, fn_ret_t, fn_args_t...)                                                                     \
fn_ret_t (*orig_##name)(fn_args_t);                                                                                  \
fn_ret_t fake_##name(fn_args_t);                                                                                     \
/* __attribute__((constructor)) */ static void install_hook_##name() {                                               \
void *sym_addr = DobbySymbolResolver(NULL, #name);                                                                 \
DobbyHook(sym_addr, (dobby_dummy_func_t)fake_##name, (dobby_dummy_func_t *)&orig_##name);                          \
pac_strip(orig_##name);                                                                                            \
printf("install hook %s:%p:%p\n", #name, sym_addr, orig_##name);                                                   \
}                                                                                                                    \
fn_ret_t fake_##name(fn_args_t)

install_hook(SSL_read, int, SSL *ssl, void *buf, int num) {
    int result = orig_SSL_read(ssl, buf, num);
    if (result > 0) {
        auto bytes = static_cast<unsigned char *>(buf);
        auto len = result;
        process_ssl_read(bytes, len);
    }
    return result;
}

install_hook(SSL_write, int, SSL *ssl, void *buf, int num) {
    int result = orig_SSL_write(ssl, buf, num);

    if (result > 0) {
        auto bytes = static_cast<unsigned char *>(buf);
        auto len = result;
        process_ssl_write(bytes, len);
    }
    return result;
}
