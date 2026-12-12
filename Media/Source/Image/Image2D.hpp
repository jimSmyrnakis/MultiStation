#pragma once
#include <stdint.h>
#include <stddef.h>
#include <vector>
namespace MultiStation {

    struct Image2D
    {
        uint32_t Width = 0;
        uint32_t Height = 0;

        std::vector<uint8_t> Pixels;
    };

}
