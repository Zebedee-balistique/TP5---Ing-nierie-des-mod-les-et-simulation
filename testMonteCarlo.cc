#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>
#include "CLHEP/Random/MTwistEngine.h"

double computeSphereVolume(int numOfPoints)
{
    //INITIALISATION DES VARIABLES
    CLHEP::MTwistEngine * mtRng = new CLHEP::MTwistEngine();
    
    double fRn;
    int insideSphere = 0;

    mtRng->restoreStatus("Config.conf");
    //J'initialise mon aléatoire à partir de ce que j'ai enregistré

    int i;

    for(i = 0; i < numOfPoints; i++) //Boucle de génération de points
    {
        double x = mtRng->flat();
        double y = mtRng->flat();
        double z = mtRng->flat();
        //Chaque point est 3 nombre générés aléatoirement
        double distance = x * x + y * y + z * z;
        //Vérification de si le point est dans la sphère
        if (distance <= 1.0) insideSphere++;
    }

    return (8. * (double) insideSphere/ (double) numOfPoints);
}

int main()
{
    //INITIALISATION DES VARIABLES
    int i;
    double total = 0;

    for (i = 0; i < 30; i++) //Boucle des réplications
    {
        total += computeSphereVolume(1000000);
    }

    printf("The volume is %f for %d iterations\n", total/30.0, total);

    return 0;
}