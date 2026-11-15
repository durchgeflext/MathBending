#pragma once

#ifndef AVX512_SET
    #if defined(__AVX512__)
        #define AVX512_SET
        #define AVX2_SET
    #endif
#endif

#ifndef AVX2_SET
    #if defined(__AVX2__)
        #define AVX2_SET
    #endif
#endif