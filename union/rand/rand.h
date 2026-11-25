#include "in.h"

std::random_device rd;
std::mt19937 gen(rd());

int intRand(int start, int finish)
{

    std::uniform_int_distribution<> distrib(start, finish - 1);
    int random_number = distrib(gen);
    // int random_number = (std::rand() % finish) + start; // rand() return a number between ​0​ and RAND_MAX
    // std::string ret = "random = " + std::to_string(random_number);
    // printf(ret.c_str());
    return random_number;                               // random_number;
};

struct PointF
{
    double x;
    double y;
};

struct Delta
{
    double deltaX;
    double deltaY;
};

Delta getDeltas(PointF a, PointF b)
{
    double deltaX = b.x - a.x;
    double deltaY = b.y - a.y;
    return {deltaX, deltaY};
}

Delta getDeltas(PointF &a, PointF &b)
{
    double deltaX = b.x - a.x;
    double deltaY = b.y - a.y;
    return {deltaX, deltaY};
}

Delta getDeltas(PointF *a, PointF *b)
{
    double deltaX = b->x - a->x;
    double deltaY = b->y - a->y;
    return {deltaX, deltaY};
}

double getDis(Delta &del)
{
    double c = sqrt(del.deltaX * del.deltaX + del.deltaY * del.deltaY);
    return c;
};

// double getDis(Delta del)
// {
//     double c = sqrt(del.deltaX * del.deltaX + del.deltaY * del.deltaY);
//     return c;
// };

double getDis(Delta *del)
{
    double c = sqrt(del->deltaX * del->deltaX + del->deltaY * del->deltaY);
    return c;
};

double getConor(Delta &del)
{
    double conorData = atan2(del.deltaY, del.deltaX);
    return conorData;
};

double getConor(Delta *del)
{
    double conorData = atan2(del->deltaY, del->deltaX);
    return conorData;
};

double radToDeg(double rad)
{
    return rad * 180 / M_PI;
}

double degToRad(double deg)
{
    return deg * (M_PI / 180);
}
