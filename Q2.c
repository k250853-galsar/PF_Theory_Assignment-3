#include <stdio.h>

int calculateFuel(int fuel, int consumption, int recharge, int solarBonus, 
                 int planet, int totalPlanets) {
    
    if (fuel <= 0) {
        printf("Planet %d: Fuel exhausted! Mission failed.\n", planet);
        return 0;
    }
    
    if (planet > totalPlanets) {
        printf("All %d planets visited successfully! Mission completed.\n", totalPlanets);
        return 1;
    }
    
    fuel -= consumption;
    printf("Planet %d: After consumption - Fuel Remaining = %d\n", planet, fuel);
    
    if (fuel <= 0) {
        printf("Planet %d: Fuel exhausted after consumption! Mission failed.\n", planet);
        return 0;
    }
    
    fuel += recharge;
    printf("Planet %d: After recharge - Fuel Remaining = %d\n", planet, fuel);
    
    if (planet % 4 == 0) {
        fuel += solarBonus;
        printf("Planet %d: Solar recharge! Fuel Remaining = %d\n", planet, fuel);
    }
    
    printf("Planet %d: Final Fuel Remaining = %d\n\n", planet, fuel);
    
    return calculateFuel(fuel, consumption, recharge, solarBonus, planet + 1, totalPlanets);
}

int main() {
    int initialFuel = 100;
    int consumptionPerPlanet = 20;
    int gravitationalRecharge = 5;
    int solarBonus = 15;
    int totalPlanets = 8;
    int currentPlanet = 1;
    
    printf("=== Spacecraft Fuel Tracking Simulation ===\n");
    printf("Initial Fuel: %d\n", initialFuel);
    printf("Consumption per planet: %d\n", consumptionPerPlanet);
    printf("Gravitational recharge: %d\n", gravitationalRecharge);
    printf("Solar bonus (every 4th planet): %d\n", solarBonus);
    printf("Total planets to visit: %d\n\n", totalPlanets);
    
    int result = calculateFuel(initialFuel, consumptionPerPlanet, 
                              gravitationalRecharge, solarBonus, 
                              currentPlanet, totalPlanets);
    
    if (result) {
        printf("\nMission Status: SUCCESS\n");
    } else {
        printf("\nMission Status: FAILED\n");
    }
    
    return 0;
}
