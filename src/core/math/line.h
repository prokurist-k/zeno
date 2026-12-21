#ifndef LINE_H
#define LINE_H

#include "point.h"
#include <vector>
namespace Raster
{
std::vector<SPointInt> LineHorizontal(SPointInt start, SPointInt end);
std::vector<SPointInt> LineVertical(SPointInt start, SPointInt end);
std::vector<SPointInt> Line(SPointInt start, SPointInt end);
}

#endif // LINE_H
