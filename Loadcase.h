#pragma once
struct reactionForces
{
	double Ra;
	double Rb;


};

reactionForces loading(double Wp, double Wg, double Fg, double l4, double l3, double l2);

struct vonmises
{
	double principleStress_1;
	double principleStress_3;
	double vonmisesStress;
};

vonmises getStress(double bendingMoment, double Torque, double radius);