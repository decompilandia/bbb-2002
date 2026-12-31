/*
 * Scene Test - Season Simulation with Position Updates
 * Compile: gcc -o scene_test tools/scene_test.c src/scene.c src/fsm.c src/game.c src/needs.c -Isrc -lm
 * Run: ./scene_test [ticks] [scene1.ppm] [scene2.ppm]
 */

#include <stdio.h>
#include <stdlib.h>
#include "scene.h"

int main(int argc, char *argv[])
{
    printf("BBB 2002 Scene Test\n");
    printf("==================\n\n");
    
    return scene_test_main(argc, argv);
}
