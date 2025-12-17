// Générer des nombres dans un fichier binaire (pour test DIE HARD de G. Marsaglia)
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>
#include "CLHEP/Random/MTwistEngine.h" // Entête pour MT dans la bibliothèque CLHEP
#include <fstream>
#include <chrono>
#include <iostream>
#include <unistd.h>


int main()
{
    //INITIALISATION DES VARIABLES
    
    CLHEP::MTwistEngine * mtRng = new CLHEP::MTwistEngine();
    //Le générateur aléatoire 

    int fId;
    double fRn;
    unsigned int iRn;

    mtRng->restoreStatus("Config.conf");
    //Je récupère le statut enregistré

    // Fichier binaire pour tests Die Hard
    fId = open("./qrngb",O_CREAT|O_TRUNC|O_WRONLY,S_IRUSR|S_IWUSR);
    
    // Le test de Die Hard est sur 3 millions de nombres
    for(int i = 1; i < 3000000; i++)
    {
        fRn = mtRng->flat(); // Génération uniforme avec MT
        iRn = (unsigned int) (fRn * UINT_MAX);
        
        write(fId, &iRn, sizeof(unsigned int));
    }

    close(fId); //Je referme le fichier

    //mtRng->saveStatus("Config.conf"); //Je sauvegarde mon statut
    delete mtRng; //Je libère l'espace mémoire

    return 0;
}



int main()
{

    //INITIALISATION DS VARIABLES
    CLHEP::MTwistEngine * mtRng = new CLHEP::MTwistEngine();

    int fId;
    double fRn;
    unsigned int iRn;

    // Fichier binaire pour tests Die Hard
    fId = open("./qrngb",O_CREAT|O_TRUNC|O_WRONLY,S_IRUSR|S_IWUSR);
    std::fstream config("Config.conf", std::ios::app);
    std::ofstream temp("Config_temp.conf");

    std::string config_iterator;
    //String contenant les bouts de Config.conf
    
    auto t0 = std::chrono::steady_clock::now();
    //Initialisation du chronomètre

    for (int j = 0; j < 40; j++)
    {
        mtRng = new CLHEP::MTwistEngine();

        std::getline(config, config_iterator);
        temp << config_iterator;
        //Je récupère la config suivante dans Config.conf
        //Je la mets dans Config_temp

        mtRng->restoreStatus("Config_temp.conf");
        // Le test de Die Hard est sur 3 millions de nombres
        for(int i = 1; i < 30000; i++)
        {
            fRn = mtRng->flat(); // Génération uniforme avec MT
            iRn = (unsigned int) (fRn * UINT_MAX);
            
            write(fId, &iRn, sizeof(unsigned int));
        }
        //mtRng->saveStatus("Config_temp.conf");

        //config << temp.rdbuf();
        //config << "\n\n";
    }
        
    auto t1 = std::chrono::steady_clock::now();
    //Fin du chronomètre

    std::chrono::duration<double> dt = t1 - t0;
    std::cout << "Temps de calcul séquentiel : " << dt.count() << "\n";
    //Affichage de chronomètre
    close(fId);

    delete mtRng;

    return 0;
}



int main()
{
    //INITIALISATION DES VARIABLES

    CLHEP::MTwistEngine * mtRng = new CLHEP::MTwistEngine();

    int fId;
    double fRn;
    unsigned int iRn;

    // Fichier binaire pour tests Die Hard
    fId = open("./qrngb",O_CREAT|O_TRUNC|O_WRONLY,S_IRUSR|S_IWUSR);
    std::fstream config("Config.conf", std::ios::app);
    std::ofstream temp("Config_temp.conf");

    std::string config_iterator;

    int process = 2;
    int k;

    //Lancement du chronomètre
    auto t0 = std::chrono::steady_clock::now();

    for (k = 0; k < process; k++)
    {
        pid_t pid = fork(); //Je prépare le fork

        if (pid == 0) {

            int l;
            //J'avance dans Config selon ma boucle
            for (l = 0; l < k*20 ; l++)
            {
                std::getline(config, config_iterator);
            }

            for (int j = 0; j < 20; j++)
            {
                //Le code classique de Die Hard
                mtRng = new CLHEP::MTwistEngine();

                std::getline(config, config_iterator);
                temp << config_iterator;

                mtRng->restoreStatus("Config_temp.conf");
                // Le test de Die Hard est sur 3 millions de nombres
                for(int i = 1; i < 30000; i++)
                {
                    fRn = mtRng->flat(); // Génération uniforme avec MT
                    iRn = (unsigned int) (fRn * UINT_MAX);
                    
                    write(fId, &iRn, sizeof(unsigned int));
                }
                //mtRng->saveStatus("Config_temp.conf");

                //config << temp.rdbuf();
                //config << "\n\n";
            }

            _exit(0); //Je marque la fin du fork
        }

        //J'attends que les exécutions parallèles se regroupent
        int process_iterator;
        for (process_iterator = 0; process_iterator < process; process_iterator++)
        {
            wait(nullptr);
        }
    }

    auto t1 = std::chrono::steady_clock::now();
    //Fin du chronomètre

    std::chrono::duration<double> dt = t1 - t0;
    std::cout << "Temps de calcul séquentiel : " << dt.count() << "\n";
    //Affichage du temps

    close(fId);

    delete mtRng;

    return 0;
}

