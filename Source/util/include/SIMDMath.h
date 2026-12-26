/*
Copyright (C) 2020 Phillip Lamp
This file is part of the CTAGDRC project <https://github.com/p-hlp/CTAGDRC>.

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 3 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
#pragma once
#include "../JuceLibraryCode/JuceHeader.h"

namespace SIMDMath
{
    // Adds in four lanes and in the order of the SSE code this was, so the result is the same to the bit on every processor
    inline float sum(const float* src, int num)
    {
        float lanes[4] = {};
        int i = 0;
        const int rounddown = num - (num % 16);

        for (; i < rounddown; i += 16)
            for (int j = 0; j < 4; ++j)
            {
                lanes[j] += src[i + j] + src[i + 4 + j];
                lanes[j] += src[i + 8 + j] + src[i + 12 + j];
            }

        for (; i < num; i++)
            lanes[0] += src[i];

        return (lanes[0] + lanes[1]) + (lanes[2] + lanes[3]);
    }
}
