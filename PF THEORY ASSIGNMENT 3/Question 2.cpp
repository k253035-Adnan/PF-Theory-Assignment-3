#include <stdio.h>

int travel(int fuel, int use, int regen, int solar, int p, int last) {
    if(fuel <= 0) {
        printf("Planet %d: Fuel = 0\n", p);
        return 0;
    }
    if(p > last) {
        printf("All planets visited. Fuel left = %d\n", fuel);
        return 1;
    }

    fuel -= use;
    if(fuel < 0) fuel = 0;

    if(p % 3 == 0) fuel += regen;
    if(p % 4 == 0) fuel += solar;

    printf("Planet %d: Fuel = %d\n", p, fuel);

    if(fuel <= 0) {
        printf("Fuel finished at planet %d\n", p);
        return 0;
    }

    return travel(fuel, use, regen, solar, p+1, last);
}

int main() {
    int fuel = 200;
    int use = 30;
    int regen = 20;
    int solar = 40;
    int total = 10;

    int ok = travel(fuel, use, regen, solar, 1, total);

    if(ok) printf("Journey completed.\n");
    else printf("Journey failed.\n");

    return 0;
}

