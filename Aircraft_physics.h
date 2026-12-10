
#include "CM_Lookuptables.h"
#include "bodyforces.h"

#include <cmath>
#include <algorithm>

class AircraftPhysics
{
public:

    Throttlemode throttle = Throttlemode::max;
    // Aircraft states: body velocities (m/s)
    double u = 0.0;
    double v = 0.0;
    double w = 0.0;

    // Angular rates (rad/s)
    double p = 0.0;
    double q = 0.0;
    double r = 0.0;

    // Euler angles (rad)
    double phi = 0.0;
    double theta = 0.0;
    double psi = 0.0;

    // Position (m), NED coordinates
    double X = 0.0;
    double Y = 0.0;
    double Z = 0.0;

    // Control surfaces (degrees)
    double delta_h = 0.0;
    double delta_a = 0.0;
    double delta_r = 0.0;

    // State derivatives
    double udot = 0.0;
    double vdot = 0.0;
    double wdot = 0.0;

    double pdot = 0.0;
    double qdot = 0.0;
    double rdot = 0.0;

    double phidot = 0.0;
    double thetadot = 0.0;
    double psidot = 0.0;

    double Xdot = 0.0;
    double Ydot = 0.0;
    double Zdot = 0.0;

    // Functions
    void UpdateAircraft();
    void IntegrateStates(double DeltaTime);
};
