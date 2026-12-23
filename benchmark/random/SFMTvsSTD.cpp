#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <thread>

#include "BenchmarkMacros.hpp"
#include "MathBending/random/MersenneTwister.hpp"

int main(int argc, char** argv) {
    size_t samples = 50'000'000;
    if (argc >= 2) {
        samples = std::stoi(argv[1]);
    }
    std::mt19937 stdMT_32; //NOLINT(cert-msc51-cpp)
    MathBending::SIMDFastMersenneTwister<uint32_t> sfmt_32;

    SLEEP(2);

    //------------------32 bit std::mt19937----------------------
    TimePoint start = NOW;
    for (size_t i = 0; i < samples; i++) {
        uint32_t rand = stdMT_32();
        DO_NOT_OPTIMIZE(rand);
    }
    TimePoint end = NOW;

    double elapsed =
        static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(end - start).count()) / 1'000;
    std::cout << std::fixed << std::setprecision(3) << "Generating " << samples
              << " random 32 bit numbers using std::mt19937 took " << elapsed << " ms" << std::endl;

    SLEEP(2);

    //--------------------32 bit sfmt------------------------------
    start = NOW;
    for (size_t i = 0; i < samples; i++) {
        uint32_t rand = sfmt_32();
        DO_NOT_OPTIMIZE(rand);
    }
    end = NOW;

    Nanoseconds time = nsCount(start, end);
    std::cout << std::fixed << std::setprecision(3) << "Generating " << samples
              << " random 32 bit numbers using MathBending::SFMT took " << toHumanReadable(time) << std::endl;


    std::mt19937_64 stdMT_64; //NOLINT(cert-msc51-cpp)
    MathBending::SIMDFastMersenneTwister<uint64_t> sfmt_64;

    SLEEP(2);

    //------------------64 bit std::mt19937----------------------
    start = NOW;
    for (size_t i = 0; i < samples; i++) {
        uint64_t rand = stdMT_64();
        DO_NOT_OPTIMIZE(rand);
    }
    end = NOW;

    time = nsCount(start, end);
    std::cout << std::fixed << std::setprecision(3) << "Generating " << samples
              << " random 64 bit numbers using std::mt19937 took " << toHumanReadable(time) << std::endl;

    SLEEP(2);

    //--------------------64 bit sfmt------------------------------
    start = NOW;
    for (size_t i = 0; i < samples; i++) {
        uint64_t rand = sfmt_64();
        DO_NOT_OPTIMIZE(rand);
    }
    end = NOW;

    time = nsCount(start, end);
    std::cout << std::fixed << std::setprecision(3) << "Generating " << samples
              << " random 64 bit numbers using MathBending::SFMT took " << toHumanReadable(time) << std::endl;
}
