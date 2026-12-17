#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <limits>
#include <string>

using namespace std;

const int wheatPerPerson = 20;
const int landPerPerson = 10;
const string fileName = "savedData.txt";

int yearNumber;
int population;
int wheat;
int land;
int price;

int starved;
int arrived;
int plague;
int harvest;
int perAcre;
int rats;

int eaten;
int sown;
int totalStarved;
float percentSum;
int lost;

int readNumber(int& value);
int load();
int save();
void eraseSave();
void start();
void PrintReport();
int askBuy(int& value);
int askSell(int& value);
int askFeed(int& value, int availableWheat);
int askPlant(int& value, int availableLand, int availableWheat);
bool Ask();
void nextRound();
void grade();
void invalidOrder();
void thinkAgainAboutWheat(int availableWheat);
void thinkAgainAboutLand(int availableLand);
int seedRequired(int acres);

int readNumber(int& value)
{
    if (cin >> value)
    {
        return 1;
    }

    if (cin.eof())
    {
        return 2;
    }

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "PLEASE ENTER A NUMBER. NOW THEN,\n";
    return 0;
}

void start()
{
    yearNumber = 1;
    population = 100;
    wheat = 2800;
    land = 1000;
    price = 0;
    starved = 0;
    arrived = 0;
    plague = 0;
    harvest = 0;
    perAcre = 0;
    rats = 0;
    eaten = 0;
    sown = 0;
    totalStarved = 0;
    percentSum = 0.0f;
    lost = 0;
}

int save()
{
    ofstream file(fileName.c_str());
    if (!file)
    {
        return 0;
    }

    file << yearNumber << ' ' << population << ' ' << wheat << ' ' << land << '\n';
    file << price << ' ' << starved << ' ' << arrived << ' ' << plague << '\n';
    file << harvest << ' ' << perAcre << ' ' << rats << '\n';
    file << totalStarved << ' ' << setprecision(9) << percentSum << '\n';

    return file.good() ? 1 : 0;
}

int load()
{
    ifstream file(fileName.c_str());
    if (!file)
    {
        return 0;
    }

    int savedYear;
    int savedPopulation;
    int savedWheat;
    int savedLand;
    int savedPrice;
    int savedStarved;
    int savedArrived;
    int savedPlague;
    int savedHarvest;
    int savedPerAcre;
    int savedRats;
    int savedTotalStarved;
    float savedPercentSum;

    file >> savedYear >> savedPopulation >> savedWheat >> savedLand;
    file >> savedPrice >> savedStarved >> savedArrived >> savedPlague;
    file >> savedHarvest >> savedPerAcre >> savedRats;
    file >> savedTotalStarved >> savedPercentSum;

    if (file.fail() || savedYear < 1 || savedYear > 11 ||
        savedPopulation < 0 || savedWheat < 0 || savedLand < 0)
    {
        return 0;
    }

    yearNumber = savedYear;
    population = savedPopulation;
    wheat = savedWheat;
    land = savedLand;
    price = savedPrice;
    starved = savedStarved;
    arrived = savedArrived;
    plague = savedPlague;
    harvest = savedHarvest;
    perAcre = savedPerAcre;
    rats = savedRats;
    totalStarved = savedTotalStarved;
    percentSum = savedPercentSum;
    eaten = 0;
    sown = 0;
    lost = 0;

    return 1;
}

void eraseSave()
{
    remove(fileName.c_str());
}

void PrintReport()
{
    cout << "\nHAMURABI:  I BEG TO REPORT TO YOU,\n";
    cout << "IN YEAR " << yearNumber << " OF YOUR GREAT REIGN\n";

    if (starved > 0 && arrived > 0)
    {
        cout << starved << " PEOPLE STARVED, " << arrived << " CAME TO THE CITY.\n";
    }
    else
    {
        if (starved > 0)
        {
            cout << starved << " PEOPLE STARVED.\n";
        }
        if (arrived > 0)
        {
            cout << arrived << " CAME TO THE CITY.\n";
        }
    }

    if (plague == 1)
    {
        cout << "A HORRIBLE PLAGUE STRUCK! HALF THE PEOPLE DIED.\n";
    }

    cout << "POPULATION IS NOW " << population << "\n";

    if (yearNumber > 1)
    {
        cout << "YOU HARVESTED " << harvest << " BUSHELS, "
            << perAcre << " BUSHELS PER ACRE.\n";
        cout << "RATS ATE " << rats << " BUSHELS.\n";
    }

    cout << "THE CITY NOW OWNS " << land << " ACRES.\n";
    cout << "YOU NOW HAVE " << wheat << " BUSHELS IN STORE.\n";
}

void invalidOrder()
{
    cout << "\nHAMURABI:  I CANNOT DO WHAT YOU WISH.\n";
    cout << "GET YOURSELF ANOTHER STEWARD!!!!!\n";
    lost = 3;
}

void thinkAgainAboutWheat(int availableWheat)
{
    cout << "HAMURABI:  THINK AGAIN. YOU HAVE ONLY\n";
    cout << availableWheat << " BUSHELS OF GRAIN. NOW THEN,\n";
}

void thinkAgainAboutLand(int availableLand)
{
    cout << "HAMURABI:  THINK AGAIN. YOU OWN ONLY "
        << availableLand << " ACRES. NOW THEN,\n";
}

int seedRequired(int acres)
{
    return (acres + 1) / 2;
}

int askBuy(int& value)
{
    cout << "HOW MANY ACRES OF LAND DO YOU WISH TO BUY? ";
    int inputStatus = readNumber(value);
    if (inputStatus != 1)
    {
        return inputStatus == 2 ? 2 : 0;
    }

    if (value < 0)
    {
        invalidOrder();
        return 2;
    }

    if (static_cast<long long>(value) * price > wheat)
    {
        thinkAgainAboutWheat(wheat);
        return 0;
    }

    return 1;
}

int askSell(int& value)
{
    cout << "HOW MANY ACRES OF LAND DO YOU WISH TO SELL? ";
    int inputStatus = readNumber(value);
    if (inputStatus != 1)
    {
        return inputStatus == 2 ? 2 : 0;
    }

    if (value < 0)
    {
        invalidOrder();
        return 2;
    }

    if (value > land)
    {
        thinkAgainAboutLand(land);
        return 0;
    }

    return 1;
}

int askFeed(int& value, int availableWheat)
{
    cout << "HOW MANY BUSHELS OF WHEAT DO YOU WISH TO FEED YOUR PEOPLE? ";
    int inputStatus = readNumber(value);
    if (inputStatus != 1)
    {
        return inputStatus == 2 ? 2 : 0;
    }

    if (value < 0)
    {
        invalidOrder();
        return 2;
    }

    if (value > availableWheat)
    {
        thinkAgainAboutWheat(availableWheat);
        return 0;
    }

    return 1;
}

int askPlant(int& value, int availableLand, int availableWheat)
{
    cout << "HOW MANY ACRES OF LAND DO YOU WISH TO PLANT WITH SEED? ";
    int inputStatus = readNumber(value);
    if (inputStatus != 1)
    {
        return inputStatus == 2 ? 2 : 0;
    }

    if (value < 0)
    {
        invalidOrder();
        return 2;
    }

    if (value > availableLand)
    {
        thinkAgainAboutLand(availableLand);
        return 0;
    }

    if (seedRequired(value) > availableWheat)
    {
        thinkAgainAboutWheat(availableWheat);
        return 0;
    }

    if (value > population * landPerPerson)
    {
        cout << "BUT YOU HAVE ONLY " << population
            << " PEOPLE TO TEND THE FIELDS. NOW THEN,\n";
        return 0;
    }

    return 1;
}

bool Ask()
{
    int buy = 0;
    int sell = 0;
    int feed = 0;
    int plant = 0;
    int result = 0;

    while (result != 1)
    {
        result = askBuy(buy);
        if (result == 2)
        {
            return false;
        }
    }

    if (buy == 0)
    {
        result = 0;
        while (result != 1)
        {
            result = askSell(sell);
            if (result == 2)
            {
                return false;
            }
        }
    }

    int availableWheat = wheat - buy * price + sell * price;
    int availableLand = land + buy - sell;

    result = 0;
    while (result != 1)
    {
        result = askFeed(feed, availableWheat);
        if (result == 2)
        {
            return false;
        }
    }

    availableWheat -= feed;

    result = 0;
    while (result != 1)
    {
        result = askPlant(plant, availableLand, availableWheat);
        if (result == 2)
        {
            return false;
        }
    }

    wheat = availableWheat - seedRequired(plant);
    land = availableLand;
    eaten = feed;
    sown = plant;

    return true;
}

void nextRound()
{
    perAcre = rand() % 6 + 1;
    harvest = sown * perAcre;
    wheat += harvest;

    int maximumRats = static_cast<int>(wheat * 0.07);
    rats = rand() % (maximumRats + 1);
    wheat -= rats;

    int fed = eaten / wheatPerPerson;
    if (fed >= population)
    {
        starved = 0;
    }
    else
    {
        starved = population - fed;
    }

    if (population > 0)
    {
        percentSum += static_cast<float>(starved) / population * 100.0f;
    }
    totalStarved += starved;

    if (starved * 100 > population * 45)
    {
        lost = 1;
        return;
    }

    population -= starved;

    arrived = starved / 2 + (5 - perAcre) * wheat / 600 + 1;
    if (arrived < 0)
    {
        arrived = 0;
    }
    if (arrived > 50)
    {
        arrived = 50;
    }

    population += arrived;

    if (rand() % 100 < 15)
    {
        plague = 1;
        population /= 2;
    }
    else
    {
        plague = 0;
    }

    if (population <= 0)
    {
        lost = 2;
    }
}

void grade()
{
    float averageStarved = percentSum / 10.0f;
    float landPerCitizen = population > 0
        ? static_cast<float>(land) / population
        : 0.0f;

    cout << "\nIN YOUR 10-YEAR TERM OF OFFICE, "
        << fixed << setprecision(2) << averageStarved
        << " PERCENT OF THE POPULATION STARVED PER YEAR ON AVERAGE,\n";
    cout << "I.E., A TOTAL OF " << totalStarved << " PEOPLE DIED!!\n";
    cout << "YOU ENDED WITH " << landPerCitizen << " ACRES PER PERSON.\n\n";

    if (averageStarved > 33.0f && landPerCitizen < 7.0f)
    {
        cout << "DUE TO THIS EXTREME MISMANAGEMENT YOU HAVE NOT ONLY\n";
        cout << "BEEN IMPEACHED AND THROWN OUT OF OFFICE BUT YOU HAVE\n";
        cout << "ALSO BEEN DECLARED 'NATIONAL FINK' !!\n";
    }
    else if (averageStarved > 10.0f && landPerCitizen < 9.0f)
    {
        cout << "YOUR HEAVY-HANDED PERFORMANCE SMACKS OF NERO AND IVAN IV.\n";
        cout << "THE PEOPLE (REMAINING) FIND YOU AN UNPLEASANT RULER, AND,\n";
        cout << "FRANKLY, HATE YOUR GUTS!\n";
    }
    else if (averageStarved > 3.0f && landPerCitizen < 10.0f)
    {
        cout << "YOUR PERFORMANCE COULD HAVE BEEN SOMEWHAT BETTER, BUT\n";
        cout << "REALLY WASN'T TOO BAD AT ALL.\n";
        cout << "MANY PEOPLE WOULD LIKE TO SEE YOU LEAD THE CITY AGAIN.\n";
    }
    else
    {
        cout << "A FANTASTIC PERFORMANCE!!! CHARLEMAGNE, DISRAELI, AND\n";
        cout << "JEFFERSON COMBINED COULD NOT HAVE DONE BETTER!\n";
    }
}

int main()
{
    srand(static_cast<unsigned int>(time(NULL)));

    cout << "\t\tHAMURABI\n";
    cout << "\tRuler of ancient Egypt\n\n";

    if (load() == 1)
    {
        int option = 0;
        int inputStatus = 0;

        do
        {
            cout << "\nTHERE IS A SAVED GAME (YEAR " << yearNumber << ")\n";
            cout << "1. CONTINUE GAME\n";
            cout << "2. START A NEW GAME\n";
            cout << "CHOOSE AN OPTION: ";
            inputStatus = readNumber(option);
            if (inputStatus == 2)
            {
                return 0;
            }
            if (inputStatus == 1 && option != 1 && option != 2)
            {
                cout << "INVALID OPTION!\n";
            }
        } while (inputStatus != 1 || (option != 1 && option != 2));

        if (option == 2)
        {
            eraseSave();
            start();
        }
    }
    else
    {
        start();
    }

    lost = 0;

    while (yearNumber <= 10 && lost == 0)
    {
        PrintReport();

        int option = 0;
        int inputStatus = 0;

        do
        {
            cout << "\n1. KEEP RULING\n";
            cout << "2. SAVE AND EXIT\n";
            cout << "CHOOSE AN OPTION: ";
            inputStatus = readNumber(option);
            if (inputStatus == 2)
            {
                save();
                return 0;
            }
            if (inputStatus == 1 && option != 1 && option != 2)
            {
                cout << "INVALID OPTION!\n";
            }
        } while (inputStatus != 1 || (option != 1 && option != 2));

        if (option == 2)
        {
            if (save() == 1)
            {
                cout << "\nGAME SAVED, COME BACK SOON MY LORD.\n";
            }
            else
            {
                cout << "\nCOULD NOT SAVE THE GAME.\n";
            }
            return 0;
        }

        price = rand() % 10 + 17;
        cout << "\nLAND IS TRADING AT " << price << " BUSHELS PER ACRE.\n";

        if (!Ask())
        {
            if (lost == 3)
            {
                break;
            }
            save();
            return 0;
        }

        nextRound();

        if (lost == 0)
        {
            yearNumber++;
            save();
        }
    }

    if (lost == 1)
    {
        cout << "\nYOU STARVED " << starved << " PEOPLE IN ONE YEAR!!!\n";
        cout << "DUE TO THIS EXTREME MISMANAGEMENT YOU HAVE NOT ONLY\n";
        cout << "BEEN IMPEACHED AND THROWN OUT OF OFFICE BUT YOU HAVE\n";
        cout << "ALSO BEEN DECLARED 'NATIONAL FINK' !!\n";
    }
    else if (lost == 2)
    {
        cout << "THE WHOLE POPULATION OF THE CITY DIED. GAME OVER.\n";
    }
    else if (lost == 3)
    {
    }
    else
    {
        grade();
    }

    cout << "\nSO LONG FOR NOW.\n";
    eraseSave();
    return 0;
}
