// sensor based input method is used for soil calculations.
// soil moisture sensor
// rule based / threshold method
#include <iostream>
#include <windows.h>
#include <time.h>
#include <string>
#include <stdlib.h>

using namespace std;

// GLOBAL VARIABLES

int soilMoisture = 50;
float temperature = 25.0;
string weatherCondition = "Clear";
float totalWaterUsed = 0.0;
int irrigationCount = 0;
int autoIrrigationCount = 0;
int manualIrrigationCount = 0;
bool emergencyMode = false;

// FUNCTION PROTOTYPING

void sleepScreen(int ms);
void getCurrentDateAndTime();
void pause();
void clearScreen();
void displayWelcomeScreen();
void displayHeader(string title);
void displayCurrentConditions();
void monitorEnvironment();
void checkIrrigationStatus();
void executeAutomaticIrrigation(float waterAmount);
void manualIrrigationMode();
void viewWaterUsage();
void generateDailySummary();
void emergencyIrrigationMode();
void resetSystem();

void sleepScreen(int ms)
{
    Sleep(ms);
}
string currentDate = "";
string currentTime = "";
void getCurrentDateAndTime()
{
    time_t ct = time(0);
    tm *getTime = gmtime(&ct);
    char dateBuffer[80], timeBuffer[20];
    strftime(dateBuffer, sizeof(dateBuffer), "%A %Y-%m-%d ", getTime);
    strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", getTime);
    currentDate = string(dateBuffer);
    currentTime = string(timeBuffer);
}
void pause()
{
    cout << "\npress enter to continue";
    cin.ignore();
    cin.get();
}
void clearScreen()
{
    system("cls");
}
void displayHeader(string title)
{
    clearScreen();
    cout << "\n=========================================\n";
    cout << "  " << title << "\n";
    cout << "=========================================\n";
}
void displayWelcomeScreen()
{
    clearScreen();
    cout << " ______________________________________ " << endl;
    cout << "|                                      |" << endl;
    cout << "|                                      |" << endl;
    cout << "|                                      |" << endl;
    cout << "|       SMART IRRIGATION SYSTEM        |" << endl;
    cout << "|                                      |" << endl;
    cout << "|                                      |" << endl;
    cout << "|______________________________________|" << endl;
    getCurrentDateAndTime();
    cout << "DATE: " << currentDate << "| Time: " << currentTime << endl;
    pause();
}

void displayMenu()
{
    clearScreen();
    displayHeader("Main menu");
    getCurrentDateAndTime();
    cout << "DATE: " << currentDate << "| Time: " << currentTime << endl;
    cout << "1. Monitor Environment (Soil/Temp/Weather)" << endl;
    cout << "2. Check Irrigation Status (Smart Decision)" << endl;
    cout << "3. Manual Irrigation Mode" << endl;
    cout << "4. View Water Usage Statistics" << endl;
    cout << "5. Generate Daily Summary Report" << endl;
    cout << "6. Emergency Irrigation Mode" << endl;
    cout << "7. Reset System / Start New Day" << endl;
    cout << "8. Exit System" << endl;
    cout << endl;
    cout << "Current status : Soil = " << soilMoisture << " %" << " | Temperature = " << temperature << " *C | WeatherCondition = " << weatherCondition << endl;
}

void displayCurrentConditions()
{
    cout << "\n--- Current Conditions ---\n";
    cout << "Soil Moisture: " << soilMoisture << "%\n";
    cout << "Temperature: " << temperature << " *C\n";
    cout << "Weather: " << weatherCondition << "\n";
    getCurrentDateAndTime();
    cout << "Time: " << currentTime << "\n";
}

// MONITORING ENVIRONMENT

void monitorEnvironment()
{
    clearScreen();
    displayHeader("Monitor Environment");
    int moistureInput;
    float temperatureInput;
    int weatherInput;
    cout << "\nEnter Soil Moisture Level (0-100%):\n";// soil moisture method
    cout << "  0-30%  : Very Dry (Critical)\n";
    cout << "  30-50% : Moderate (Needs Water)\n";
    cout << "  50-70% : Adequate\n";
    cout << "  70-100%: Optimal\n";
    cout << "Input: ";
    cin >> moistureInput;

    if (moistureInput < 0 || moistureInput > 100)
    {
        cout << "Invalid Moisture Input";
        pause();
        return;// return back to main menu
    }
    soilMoisture = moistureInput;
    cout << "\nEnter Temperature(C):";
    cin >> temperatureInput;

    if (temperatureInput < -50 || temperatureInput > 60)
    {
        cout << "Invalid Temperature Input ";
        pause();
        return;// return to main menu
    }
    temperature = temperatureInput;

    cout << "\nEnter the Weather Condition Choice(1 - 4)" << endl;
    cout << "1. Clear" << endl;
    cout << "2. Rainy" << endl;
    cout << "3. Cloudy" << endl;
    cout << "4. Stormy" << endl;
    cin >> weatherInput;

    if (weatherInput <= 0 || weatherInput >= 5)
    {
        cout << "Invalid Weather Input:";
        pause();
        return;
    }

    switch (weatherInput)
    {
    case 1:
        weatherCondition = "Clear";
        break;
    case 2:
        weatherCondition = "Rainy";
        break;
    case 3:
        weatherCondition = "Cloudy";
        break;
    case 4:
        weatherCondition = "Storm";
        break;

    default:
        weatherCondition = "Clear";
        break;
    }

    displayCurrentConditions();
    pause();
}

// CHECK IRRIGATION STATUES

void checkIrrigationStatus()
{
    clearScreen();
    displayHeader("IRRIGATION STATUS CHECK");
    displayCurrentConditions();
    cout << "\n Smart Irrigation Analysis" << endl;
    // weather-based decision
    if (weatherCondition == "Rainy" || weatherCondition == "Storm")
    {
        cout << "Irrigation not needed \n";
        cout << "Reason: Rain Or Storm detected!" << endl;
        cout << "Recommendation: Monitor soil moisture\n";
        pause();
        return;
    }
    // Soil Moisture Decision
    bool irrigationNeeded = false;
    float recommendedWater = 0.0;
    if (soilMoisture < 30)
    {
        cout << "\nCRITICAL: Soil Moisture very low!\n";
        cout << "Status: IRRIGATION RECOMMENDED IMMEDIATELY\n";
        irrigationNeeded = true;
        recommendedWater = 15.0;
    }
    else if (soilMoisture >= 30 && soilMoisture < 50)
    {
        cout << "WARNING: Soil moisture moderate!\n";
        cout << "Status: IRRIGATION RECOMMENDED\n";
        irrigationNeeded = true;
        recommendedWater = 10.0;
    }
    else if (soilMoisture >= 50 && soilMoisture < 70)
    {
        cout << "Adequate Soil Moisture \n";
        cout << "Status: IRRIGATION OPTIONAL \n";
        irrigationNeeded = false;
        recommendedWater = 5.0;
    }
    else
    {
        cout << "Optimal Soil Moisture\n";
        cout << "Status: NO IRRIGATION STATUS" << endl;
        recommendedWater = 0;
    }

    // Temperature Adjustment
    if (temperature > 35)
    {
        cout << "\nHigh Temperature Detected";
        cout << "\nIncreasing water recommendation by 30%";
        recommendedWater += recommendedWater * 0.30;
        cout << "\nTemperature adjusted water: " << recommendedWater << " liters\n";
    }

    else if (temperature > 30)
    {
        cout << "\nWarm Temperature Detected";
        cout << "\nIncreasing water recommendation by 15%";
        recommendedWater += recommendedWater * 0.15;
        cout << "\nTemperature adjusted water: " << recommendedWater << " liters\n";
    }
    else
    {
        cout << "No Temperature Adjustment Needed!" << endl;
    }

    // Irrigation Decision
    cout << "Final Recommended water amount:" << recommendedWater << "liters" << endl;
    if (irrigationNeeded == true && recommendedWater > 0)
    {
        char choice;
        cout << "Start Automatic Irrigation. Press(Y/N):";
        cin >> choice;
        if (choice == 'Y' || choice == 'y')
        {
            executeAutomaticIrrigation(recommendedWater);
        }
        else
        {
            cout << "\nAutomatic Irrigation cancelled! \n";
        }
    }
    pause();
}

// EXECUTE AUTO IRRIGATION

void executeAutomaticIrrigation(float waterAmount)
{
    clearScreen();
    displayHeader("Starting Automatic Irrigation");
    cout << "Water to be dispensed: " << waterAmount << " litres\n";

    for (int i = 1; i <= 10; i++)
    {
        cout << "Irrigation in progress: ";
        cout << i * 10 << "% completed\n";
        Sleep(500); // fixed
    }
    cout << endl;
    soilMoisture = soilMoisture + 20;

    if (soilMoisture > 100)
    {
        soilMoisture = 100;
    }

    totalWaterUsed = totalWaterUsed + waterAmount;
    irrigationCount = irrigationCount + 1;
    autoIrrigationCount = autoIrrigationCount + 1;

    cout << "Irrigation completed successfully\n";
    cout << "Total Water Used: " << waterAmount << " litres\n";
    cout << "Soil Moisture Update: " << soilMoisture << "%\n";
    pause();
}

// MANUAL IRRIGATION
void manualIrrigationMode()
{
    clearScreen();
    displayHeader("MANUAL IRRIGATION MODE");
    if (emergencyMode)
    {
        cout << "\n    EMERGENCY MODE ACTIVE    \n";
    }
    displayCurrentConditions();
    float waterAmount;
    int duration;
    char confirm = 'N';
    cout << "\nEnter Water Amount (Max 50 Liters): ";
    cin >> waterAmount;

    if (!(waterAmount))
    {
        cout << "\nInvalid input (not a number).\n";
        cin.clear();
        cin.ignore(1000, '\n');
        pause();
        return;
    }
    if (waterAmount <= 0 || waterAmount > 50)
    {
        cout << "\nInvalid Water Amount  Must be between 0 and 50.\n";
        pause();
        return;
    }

    cout << "\nEnter Irrigation Duration in minutes (Max 60): ";
    cin >> duration;
    if (!(duration))
    {
        cout << "\nInvalid input (not a number).\n";
        cin.clear();
        cin.ignore(1000, '\n');
        pause();
        return;
    }

    if (duration <= 0 || duration > 60)
    {
        cout << "\nInvalid Duration! Must be between 0 and 60 minutes.\n";
        pause();
        return;
    }
    cout << "\nConfirm Manual Irrigation (Y/N): ";
    cin >> confirm;

    if (confirm == 'Y' || confirm == 'y')
    {
        int soilBefore = soilMoisture;
        getCurrentDateAndTime();
        cout << "\n------- Starting Manual Irrigation-------\n";
        for (int i = 1; i <= duration; i++)
        {
            cout << "Watering... Minute " << i << " of " << duration << "\r";
            cout.flush();
            sleepScreen(600);
        }
        cout << endl;
        totalWaterUsed += waterAmount;
        irrigationCount++;
        manualIrrigationCount++;

        soilMoisture += 15;

        if (soilMoisture > 100)
        {
            soilMoisture = 100;
        }
        cout << "\nManual Irrigation Completed Successfully!\n";
        cout << "Total Water Used Today: " << totalWaterUsed << " Liters\n";
        cout << "Updated Soil Moisture: " << soilMoisture << "%\n";
    }
    else
    {
        cout << "\nManual Irrigation Cancelled.\n";
        getCurrentDateAndTime();
    }
    pause();
}

void viewWaterUsage()
{
    clearScreen();
    displayHeader("Water Usage Statistics");
    getCurrentDateAndTime();
    cout << " Date: " << currentDate << "| Time: " << currentTime << endl;
    cout << "Total water used today         : " << totalWaterUsed << " litres: " << endl;
    cout << "Total number of irrigations    : " << irrigationCount << endl;
    cout << "Total Auto irrigations         : " << autoIrrigationCount << endl;
    cout << "Total Manual irrigations       : " << manualIrrigationCount << endl;

    if (irrigationCount > 0)
    {
        float AvgWaterUsed = float(totalWaterUsed) / irrigationCount;
        cout << " Average water usage per irrigation: " << AvgWaterUsed << " liters\n"
             << endl;
    }
    else
    {
        cout << "Average water usage -- N/A" << endl;
    }

    pause();
    displayHeader("Water Efficiency Rating");
    if (totalWaterUsed < 20)
    {
        cout << "Rating ------> Excellent." << endl;
        cout << "Comment: Efficient water usage." << endl;
    }
    else if (totalWaterUsed < 40)
    {
        cout << "Rating ------> GOOD." << endl;
        cout << "Comment: Water usage in is safe limits." << endl;
    }
    else if (totalWaterUsed < 60)
    {
        cout << "Usage Rating ------> MODERATE." << endl;
        cout << "Suggestion: Optimize water usage. " << endl;
    }
    else
    {
        cout << "Usage Rating ------> HIGH USAGE." << endl;
        cout << "Warning! Water usage ." << endl;
    }

    pause();
}

// GENERATE DALY SUMMARY

void generateDailySummary()
{
    clearScreen();
    displayHeader("DAILY IRRIGATION SUMMMARY REPORT");

    getCurrentDateAndTime();
    cout << "Report Generated: " << currentDate << "  " << currentTime << endl;

    cout << "--------- ENVIRONMENTAL DATA ---------" << endl;
    cout << "Current soil moisture " << soilMoisture << "% \n";
    cout << "Current Temperature " << temperature << " C \n";
    cout << "Weather Condition: " << weatherCondition << " \n\n";

    cout << "--------- IRRIGATION SUMMARY ---------" << endl;
    cout << "Total Irrigations: " << irrigationCount << endl;
    cout << "Total Auto irrigations         : " << autoIrrigationCount << endl;
    cout << "Total Manual irrigations       : " << manualIrrigationCount << endl;
    cout << "Total water used today         : " << totalWaterUsed << " litres: " << endl;
    if (irrigationCount > 0)
    {
        float AvgWaterUsed = float(totalWaterUsed) / irrigationCount;
        cout << " Average water usage per irrigation: " << AvgWaterUsed << " liters\n"
             << endl;
    }

    cout << "--------- RECOMMANDATIONS --------- " << endl;
    if (soilMoisture < 30)
    {
        cout << "  Increase irrigation frequency\n";
    }
    else if (soilMoisture > 80)
    {
        cout << "Reduce irrigation to prevent overwatering\n";
    }
    else
    {
        cout << "Irrigation schedule is optimal\n";
    }

    if (totalWaterUsed > 60)
    {
        cout << "Consider water conservation measures\n";
    }
    cout << "===========================================" << endl;
    pause();
}

// EMERGENCY MODE
void emergencyIrrigationMode()
{
    clearScreen();
    displayHeader("EMERGENCY IRRIGATION MODE");
    cout << "\n WARNING: This mode bypasses all safety checks!" << endl;

    float emergencyWater;
    cout << "\nEnter Emergency Water Amount (litres , max 100)";
    cin >> emergencyWater;

    if (emergencyWater <= 0 || emergencyWater > 100)
    {
        cout << "Invalid Water Amount!" << endl;
        emergencyMode = false;
        pause();
        return;
    }

    cout << "\n  CONFIRM EMERGENCY IRRIGATION OF " << emergencyWater << "L? (Y/N): ";
    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y')
    {
        cout << "\n--------- EMERGENCY IRRIGATION ACTIVATED ---------" << endl;
        for (int i = 1; i <= 10; i++)
        {
            cout << "Emergency Watering: " << (i * 10) << "% \r";
            cout.flush();
            sleepScreen(700);
        }
        cout << endl;

        totalWaterUsed = totalWaterUsed + emergencyWater;
        irrigationCount++;
        manualIrrigationCount++;
        soilMoisture = (soilMoisture + 30 > 100) ? 100 : soilMoisture + 30;

        cout << "\n--------- Emergency Irrigation Completed ---------" << endl;
        cout << "Water Used: " << emergencyWater << " litters\n";
    }
    else
    {
        cout << "\n--------- Emergency Irrigation Cancalled ---------" << endl;
    }
    emergencyMode = false;
    pause();
}

void resetSystem()
{
    clearScreen();
    displayHeader("RESET SYSTEM / START NEW DAY");
    
    cout << "\nThis will:\n";
    cout << "  => Generate final daily report\n";
    cout << "  => Reset all counters\n";
    cout << "  => Clear activity log\n";
    cout << "  => Maintain environmental data\n";
    cout << "\nConfirm system reset? (Y/N): ";

    char confirm ;
    cin>> confirm;
 
    if(confirm == 'Y' || confirm == 'y'){
        generateDailySummary();

        totalWaterUsed = 0.0;
        irrigationCount = 0;
        autoIrrigationCount = 0;
        manualIrrigationCount = 0;
        soilMoisture  = 50;
        temperature = 25.0;

        cout<<"\nSystem reset complete. Starting new day.\n";
    }else{
        cout<<"\n Reset cancelled"<<endl;
    }
    pause();

}

int main()
{
    displayWelcomeScreen();
    int choice;
    bool running = true;
    while (running)
    {
        displayMenu();
        cout << "Enter your choice(1 - 8):";
        cin >> choice;

        switch (choice)
        {
        case 1:
            monitorEnvironment();
            break;
        case 2:
            checkIrrigationStatus();
            break;
        case 3:
            manualIrrigationMode();
            break;
        case 4:
            viewWaterUsage();
            break;
        case 5:
            generateDailySummary();
            break;
        case 6:
            emergencyIrrigationMode();
            break;
        case 7:
            resetSystem();
            break;
        case 8:
             clearScreen();
             cout<<"\n";
             cout<<"    ========================================="<<endl;
             cout<<"         Thank you for using the smart       "<<endl;
             cout<<"       Irrigation & Water Monitoring System   "<<endl;
             cout<<"    ======================================="<<endl;

            running = false;
            break;
        default:
            cout << "\nInvalid choice! PLease Select (1 - 8)";
            pause();
            break;
        }
    }

    return 0;
}
