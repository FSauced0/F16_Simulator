#include "Aircraft_physics.h"
#include "bodyforces.h"
#include "CM_Lookuptables.h"

#include <chrono>
#include <thread>
#include <cmath>

#include <algorithm>



void AircraftPhysics::UpdateAircraft()
{
    constexpr double PiConstant = 3.14159265358979323846;
    
    const double m = 9295.4128f; //(91 188N/9.81) weight divide by gravity 
    const double g = 9.81;

    const double Ix  = 12875.0;
    const double Iy  = 75674.0;
    const double Iz  = 85552.0;
    const double Ixz = 1331.0;




    //DIMENSIONAL CHARACTERISTICS
    const double S    = 27.87;
    const double b    = 9.14; //kg/m^3
    const double cbar = 3.45; //mean aerodynamic chord
    const double rho = 1.225; //kg/m^3
    // =========================
    // Flight condition
    // =========================

    double V = std::sqrt(u*u + v*v + w*w);
    if (V < 1){
        V = 1;
    }

   

    double beta_rad = 0.0;
    if (V > 1e-6){
        beta_rad = std::asin(
            std::clamp(v / V, -1.0, 1.0)
        );
    }

    double alpha_rad = std::atan2(w, u);
    double alpha = alpha_rad * 180.0 / PiConstant;
    double beta  = beta_rad  * 180.0 / PiConstant;

    double qbar = 0.5 * rho * V * V;


    //BODY FORCES & MOMENTS
    double C_X = total_CX(
        alpha,
        beta,
        delta_h,
        q,
        V,
        cbar
    );

    double C_Y = total_CY(
        alpha,
        beta,
        delta_a,
        delta_r,
        p,
        r,
        V,
        b
    );

    double C_Z = total_CZ(
        alpha,
        beta,
        delta_h,
        q,
        V,
        cbar
    );

    double C_L = total_CL(
        alpha, beta,
        delta_h,
        delta_a, delta_r,
        p, r,
        V, b
        );

    double C_M = total_CM(
        alpha, beta,
        delta_h,
        q, V,
        cbar
        );

    double C_N = total_CN(
        alpha,
        beta,
        delta_h,
        delta_a,
        delta_r,
        p,
        r,
        V,
        b
    );

    double L = qbar * S * b    * C_L;//rolling moment
    double M = qbar * S * cbar * C_M;//pitching moment
    double N = qbar * S * b    * C_N;//yaw moment

    double Fx = qbar * S * C_X;
    double Fy = qbar * S * C_Y;
    double Fz = qbar * S * C_Z;

    // =========================
    // Engine
    // =========================

    double altitude = -Z;

    // eventually calculate Mach from atmosphere
    double speedOfSound = 340.3;
    double mach = V / speedOfSound;

    double T = thrustLookup(mach, altitude, throttle);
    // =========================
    // Translational dynamics
    // =========================

    udot = (r*v)- (q*w)-g*std::sin(theta)+ Fx/m + (T/m);

    vdot = (p*w)- (r*u)+g*std::cos(theta)*std::sin(phi)+ Fy/m;

    wdot = (q*u) - (p*v) + g*std::cos(theta)*std::cos(phi) + Fz/m;


    // =========================
    // Rotational dynamics
    // =========================

    //pdot = (((Iy-Iz)/Ix)* q*r) + (Ixz/Ix)*(rdot + p*q)+ ((qbar*S*b)/Ix)*C_L

    //qdot = (((Iz-Ix)/Iy)*p*r) + (Ixz/Iy)*(r*r + p*p)+ ((qbar*S*cbar)/Iy)*C_M //-HeR

    //rdot = (((Ix-Iy)/Iz)*p*q) + (Ixz/Iz)*(pdot + q*r)+ ((qbar*S*b)/Iz)*C_N //+HeQ
    double rhsP = L - (Iz - Iy) * q * r + Ixz * p * q;
    double rhsR = N - (Iy - Ix) * p * q - Ixz * q * r;
    double denom =Ix * Iz - Ixz * Ixz;
    pdot = (Iz * rhsP + Ixz * rhsR) / denom;
    rdot = (Ixz * rhsP + Ix * rhsR) / denom;
    qdot = (M - (Ix - Iz) * p * r - Ixz * (p*p - r*r)) / Iy;

    // =========================
    // Euler angle kinematics
    // =========================

    phidot = p + q * std::sin(phi) * std::tan(theta) + r * std::cos(phi) * std::tan(theta);

    thetadot = q * std::cos(phi)- r * std::sin(phi);

    psidot = q * std::sin(phi) / std::cos(theta) + r * std::cos(phi) / std::cos(theta);

    // =========================
    // Body -> inertial velocity
    // =========================

    Xdot = std::cos(theta) * std::cos(psi) * u + (std::sin(phi) * std::sin(theta) * std::cos(psi)- std::cos(phi) * std::sin(psi)) * v + (std::cos(phi) * std::sin(theta) * std::cos(psi)+ std::sin(phi) * std::sin(psi)) * w;

    Ydot = std::cos(theta) * std::sin(psi) * u + (std::sin(phi) * std::sin(theta) * std::sin(psi)+ std::cos(phi) * std::cos(psi)) * v  + (std::cos(phi) * std::sin(theta) * std::sin(psi)- std::sin(phi) * std::cos(psi)) * w;

    Zdot = -std::sin(theta) * u + std::sin(phi) * std::cos(theta) * v + std::cos(phi) * std::cos(theta) * w;



}
void AircraftPhysics::IntegrateStates(double DeltaTime)
{
    // Simple Euler integration

    u += udot * DeltaTime;
    v += vdot * DeltaTime;
    w += wdot * DeltaTime;

    p += pdot * DeltaTime;
    q += qdot * DeltaTime;
    r += rdot * DeltaTime;

    phi += phidot * DeltaTime;
    theta += thetadot * DeltaTime;
    psi += psidot * DeltaTime;

    X += Xdot * DeltaTime;
    Y += Ydot * DeltaTime;
    Z += Zdot * DeltaTime;


}
