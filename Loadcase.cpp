#include "Loadcase.h"
#include <cmath>


reactionForces loading(double Wp, double Wg, double Fg, double l4, double l3, double l2) {

	reactionForces load_1;

	load_1.Rb = Wp + Wg - Fg - (Wg * l4 + Wp * l3 - Fg * l4) / l2; //Calculate Reaction at bearing B 
	load_1.Ra = (Wg * l4 + Wp * l3 - Fg * l4) / l2; //Calculate Reaction at bearing A

	return load_1;

}

vonmises getStress(double bendingMoment, double Torque, double radius)
{ 
vonmises stressState;

double pi = 3.141592653;
double bendingStress = (bendingMoment * radius) / (pow(radius, 4) * pi / 4); // Mc/I
double shearStress = (Torque * radius) / (pow(radius, 4) * pi / 2); // Tc/J
double maxShear = sqrt(pow((bendingStress / 2), 2) + pow(shearStress, 2)); // Calculates Max Shear

//Calculate each principle stress

stressState.principleStress_1 = 0.5 * bendingStress + maxShear; 
stressState.principleStress_3 = 0.5 * bendingStress - maxShear; 

double sigma_1 = stressState.principleStress_1;
double sigma_3 = stressState.principleStress_3;

stressState.vonmisesStress = sqrt(pow(sigma_1, 2) - (sigma_1 * sigma_3) + pow(sigma_3, 2));

return stressState;

}