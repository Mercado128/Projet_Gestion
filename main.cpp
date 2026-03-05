#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
#include <iomanip> // setw, left

#ifdef _WIN32
#include <windows.h>
#endif

struct Event {
    std::string title;
    std::string date;        // format AAAA-MM-JJ
    std::string description;
};

/*----------------------------------------------------------
  Gestion de la console (couleurs, clear, pause)
----------------------------------------------------------*/

#ifdef _WIN32
WORD g_defaultAttributes = 0;

void initConsoleColors()
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(h, &info)) {
        g_defaultAttributes = info.wAttributes;
    }
}

void setConsoleColor(WORD color)
{
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, color);
}

void resetConsoleColor()
{
    if (g_defaultAttributes != 0) {
        setConsoleColor(g_defaultAttributes);
    }
}
#else
void initConsoleColors() {}
void setConsoleColor(unsigned short) {}
void resetConsoleColor() {}
#endif

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\x1B[2J\x1B[H";
#endif
}

void pressEnterToContinue()
{
    std::cout << "\nAppuyez sur Entrer pour revenir au menu...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/*----------------------------------------------------------
  Fonctions utilitaires sur l'entrée
----------------------------------------------------------*/

void clearInput()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

/*----------------------------------------------------------
  Affichage en haut de l'écran
----------------------------------------------------------*/

void printBanner()
{
    // Petite bannière centrée
#ifdef _WIN32
    setConsoleColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif

    std::cout << "=========================================\n";
    std::cout << "           EVENT TRACKER 3000           \n";
    std::cout << "=========================================\n";

    resetConsoleColor();
    std::cout << "\n";
}

void printMenu()
{
#ifdef _WIN32
    setConsoleColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif

    std::cout << "=============== MENU ===================\n";

    resetConsoleColor();
    std::cout << " 1. Ajouter un evenement\n";
    std::cout << " 2. Afficher les evenements\n";
    std::cout << " 3. Supprimer un evenement\n";
    std::cout << " 4. Rechercher un evenement\n";
    std::cout << " 5. Sauvegarder\n";
    std::cout << " 6. Charger\n";
    std::cout << " 7. Quitter\n";
    std::cout << "=========================================\n";
    std::cout << "Votre choix : ";
}

/*----------------------------------------------------------
  Logique métier : gestion des evenements
----------------------------------------------------------*/

void addEvent(std::vector<Event>& events)
{
    Event e;

    std::cout << "=== Ajouter un evenement ===\n";

    std::cout << "Titre : ";
    std::getline(std::cin, e.title);

    std::cout << "Date (AAAA-MM-JJ) : ";
    std::getline(std::cin, e.date);

    std::cout << "Description : ";
    std::getline(std::cin, e.description);

    events.push_back(e);

#ifdef _WIN32
    setConsoleColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif
    std::cout << "\n[OK] Evenement ajoute avec succes.\n";
    resetConsoleColor();
}

void listEvents(const std::vector<Event>& events)
{
    std::cout << "=== Liste des evenements ===\n\n";

    if (events.empty()) {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
        std::cout << "Aucun evenement enregistre.\n";
        resetConsoleColor();
        return;
    }

    // En-tête de tableau
#ifdef _WIN32
    setConsoleColor(FOREGROUND_BLUE | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif
    std::cout << std::left
              << std::setw(5)  << "#"
              << std::setw(20) << "Titre"
              << std::setw(12) << "Date"
              << "Description\n";

    std::cout << std::string(60, '-') << "\n";
    resetConsoleColor();

    // Lignes
    for (size_t i = 0; i < events.size(); ++i) {
        const Event& e = events[i];

        std::cout << std::left
                  << std::setw(5)  << (i + 1)
                  << std::setw(20) << e.title.substr(0, 18)  // coupe si trop long
                  << std::setw(12) << e.date.substr(0, 10)
                  << e.description << "\n";
    }
}

void deleteEventByTitle(std::vector<Event>& events)
{
    std::cout << "=== Supprimer un evenement ===\n";
    std::cout << "Entrez le titre exact de l'evenement a supprimer : ";

    std::string title;
    std::getline(std::cin, title);

    bool found = false;

    for (auto it = events.begin(); it != events.end();) {
        if (it->title == title) {
            it = events.erase(it);
            found = true;
        } else {
            ++it;
        }
    }

    if (found) {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif
        std::cout << "\n[OK] Evenement(s) supprime(s).\n";
    } else {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
        std::cout << "\n[!] Aucun evenement avec ce titre.\n";
    }
    resetConsoleColor();
}

void searchEventByTitle(const std::vector<Event>& events)
{
    std::cout << "=== Rechercher un evenement ===\n";
    std::cout << "Entrez le titre (ou une partie du titre) : ";

    std::string query;
    std::getline(std::cin, query);

    bool found = false;

    for (const auto& e : events) {
        if (e.title.find(query) != std::string::npos) { // recherche par sous-chaîne
            if (!found) {
                std::cout << "\nEvenements trouves :\n";
                std::cout << std::string(30, '-') << "\n";
            }
            found = true;
            std::cout << "Titre       : " << e.title << "\n";
            std::cout << "Date        : " << e.date << "\n";
            std::cout << "Description : " << e.description << "\n";
            std::cout << std::string(30, '-') << "\n";
        }
    }

    if (!found) {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
        std::cout << "\n[!] Aucun evenement ne correspond a cette recherche.\n";
        resetConsoleColor();
    }
}

bool saveEvents(const std::vector<Event>& events, const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open()) {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
        std::cout << "Erreur : impossible d'ouvrir le fichier " << filename << " pour ecriture.\n";
        resetConsoleColor();
        return false;
    }

    // Format simple : 3 lignes par evenement (titre, date, description)
    for (const auto& e : events) {
        file << e.title << "\n";
        file << e.date << "\n";
        file << e.description << "\n";
    }

#ifdef _WIN32
    setConsoleColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif
    std::cout << "\n[OK] Evenements sauvegardes dans " << filename << ".\n";
    resetConsoleColor();
    return true;
}

bool loadEvents(std::vector<Event>& events, const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open()) {
#ifdef _WIN32
        setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
        std::cout << "Erreur : impossible d'ouvrir le fichier " << filename << " pour lecture.\n";
        resetConsoleColor();
        return false;
    }

    events.clear(); // on remplace la liste actuelle par celle du fichier

    std::string title;
    std::string date;
    std::string description;

    while (std::getline(file, title)) {
        if (!std::getline(file, date)) break;
        if (!std::getline(file, description)) break;

        Event e;
        e.title = title;
        e.date = date;
        e.description = description;

        events.push_back(e);
    }

#ifdef _WIN32
    setConsoleColor(FOREGROUND_GREEN | FOREGROUND_INTENSITY);
#endif
    std::cout << "\n[OK] " << events.size()
              << " evenement(s) charges depuis " << filename << ".\n";
    resetConsoleColor();
    return true;
}

/*----------------------------------------------------------
  main
----------------------------------------------------------*/

int main()
{
    std::vector<Event> events;
    const std::string filename = "events.txt";

#ifdef _WIN32
    initConsoleColors();
#endif

    int choice = 0;
    bool running = true;

    while (running) {
        clearScreen();
        printBanner();
        printMenu();

        if (!(std::cin >> choice)) {
            std::cout << "\nEntree invalide. Veuillez entrer un nombre.\n";
            clearInput();
            pressEnterToContinue();
            continue;
        }

        // enlever le '\n' après le nombre pour pouvoir utiliser getline
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        clearScreen();
        printBanner();

        switch (choice) {
        case 1:
            addEvent(events);
            pressEnterToContinue();
            break;
        case 2:
            listEvents(events);
            pressEnterToContinue();
            break;
        case 3:
            deleteEventByTitle(events);
            pressEnterToContinue();
            break;
        case 4:
            searchEventByTitle(events);
            pressEnterToContinue();
            break;
        case 5:
            saveEvents(events, filename);
            pressEnterToContinue();
            break;
        case 6:
            loadEvents(events, filename);
            pressEnterToContinue();
            break;
        case 7:
            std::cout << "Au revoir !\n";
            running = false;
            break;
        default:
#ifdef _WIN32
            setConsoleColor(FOREGROUND_RED | FOREGROUND_INTENSITY);
#endif
            std::cout << "Choix invalide.\n";
            resetConsoleColor();
            pressEnterToContinue();
            break;
        }
    }

    return 0;
}
