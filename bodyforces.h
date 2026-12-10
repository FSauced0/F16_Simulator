#pragma once

enum class Throttlemode
{
    idle,
    mil,
    max
};

double thrustLookup(double mach, double altitude, Throttlemode mode);

double total_CX(
    double alpha,
    double beta,
    double delta_h,
    double q,
    double V,
    double cbar
);

double total_CY(
    double alpha,
    double beta,
    double delta_a,
    double delta_r,
    double p,
    double r,
    double V,
    double b
);

double total_CZ(
    double alpha,
    double beta,
    double delta_h,
    double q,
    double V,
    double cbar
);
