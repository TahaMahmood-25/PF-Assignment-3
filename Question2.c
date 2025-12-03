#include <stdio.h>

int calculateFuel (int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets, int zonePlanet);

int calculateFuel (int fuel, int consumption, int recharge, int solarBonus, int planet, int totalPlanets, int zonePlanet)  {
    if (fuel <= 0) {
        printf("No fuel remaining \n");
        return fuel;
    }

    if (planet > totalPlanets) {
        printf("All planets have been covered \n");
        return fuel;
    }


    printf("Enter the planet number where gravitational zones (for regeneration) occurs \n");
    int zones;
    scanf("%d", &zones);

    fuel = fuel - consumption;

    if (fuel <= 0) {
        printf("No fuel remaining \n");
        return fuel;
    }
    
    if (planet == zonePlanet) {
        fuel = fuel + recharge;
    }

    if (planet % 4 == 0) {
        fuel = fuel + solarBonus;
        return fuel;
    }

    printf("Planet %d: Fuel Remaining = %d\n", planet, fuel);
    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets, zonePlanet);
}
int main () {
    int fuel, consumption, recharge, solarbonus, totalPlanets, zonePlanet;
    printf("Enter initial fuel, consumption per planet, recharge amount, solarBonus, totalPlanets \n");

    scanf("%d", &fuel);
    scanf("%d", &consumption);
    scanf("%d", &recharge);
    scanf("%d", &solarbonus);
    scanf("%d", &totalPlanets);
    scanf("%d", &fuel);

    printf("Enter planet number which gives gravitational recharge (zone planet):\n");
    scanf("%d", &zonePlanet);
    calculateFuel(fuel, consumption, recharge, solarbonus, 1, totalPlanets, zonePlanet);
return 0;
}



