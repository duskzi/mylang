#ifndef MYLANG_XMACRO_H
#define MYLANG_XMACRO_H

/*
    The Divine Preprocessor.

    Abandon all macros,
    ye who expand...
*/
#define UNWRAP(...) __VA_ARGS__
#define STRINGIFY(x) #x
#define TOSTRING(x) STRINGIFY(x)

#endif /* MYLANG_XMACRO_H */