// MAE_3191_Project.cpp : This file contains the 'main' function. Program execution begins and ends there.
//
#include <iostream>
#include <algorithm>
#include "Loadcase.h"

using namespace std;


//Initialize these variables to solve loading case: 

double Torque = 865.78; //in-lbs 
double radius = 7.0 / 16.0; //shaft radius inches

double Wp = 4.65; //Weight of the pulley (lbs)
double Wg = 1.897; //Weight of the gear (lbs)
double Fg = 360.47; //Normal force due to spur gear contact (F = F_t*tan(alpha))
double l4 = 0.51; //length from right bearing center to center of pinion gear (in)
double l3 = 5; //length from right bearing center to center of CVT pulley (in)
double l2 = 1.02; //length from right bearing center to left bearing center (in)

double Sy = 45000; //Yield strength of material (psi)





int main()
{

   reactionForces load1; //Create an instance of reactionForces struct
   vonmises stress_1; //Create an instance of vonmises struct




    load1 = loading(Wp,Wg,Fg,l4,l3,l2);

    double reactionA = load1.Ra;
    double reactionB = load1.Rb; 


    double bendingMoment_1 = Wp * (l3 - l2); 
    double bendingMoment_2 = reactionB * l4; 


    double bendingMoment = max(bendingMoment_1,bendingMoment_2); //Takes the larger of the two moment values


    stress_1 = getStress(bendingMoment, Torque, radius);

    double vonmisesStress = stress_1.vonmisesStress; 
    double principle_1 = stress_1.principleStress_1;
    double principle_3 = stress_1.principleStress_3; 

    double factorOfSafety = Sy / vonmisesStress; 

    cout << "vonmises-stress: " << vonmisesStress << endl;
    cout << "Principle Stress 1: " << principle_1 << endl;
    cout << "Principle Stress 3: " << principle_3 << endl;
    cout << "Factor of Safety: " << factorOfSafety << endl;
    cout << "Reaction at point A: " << reactionA << endl;
    cout << "Reaction at point B: " << reactionB << endl;
    cout << "Force from gear: " << Fg << endl;
    

}

