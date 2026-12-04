#include <iostream>
#include <string>
#include <iomanip>
using namespace std;
const double EXCESS_BAGGAGE_FEE = 100;
const double CHILD_DISCOUNT = 0.50;
string passengerName;
int passengerAge = 0;
int selectedFlight = 0;
int travelClass = 0;
double ticketPrice = 0;
double baggageWeight = 0;
double finalTotal = 0;
bool bookingExists = false;

void welcome()
{
    cout << "Welcome to Smart Airport!" << endl;
}

int readInt(string message)
{
    int value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail())
        {
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else
        {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

double readDouble(string message)
{
    double value;

    while (true)
    {
        cout << message;
        cin >> value;

        if (cin.fail() || value < 0)
        {
            cout << "Invalid input! Please enter a valid non-negative number." << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
        else
        {
            cin.ignore(1000, '\n');
            return value;
        }
    }
}

void showMenu()
{
    cout << "\nMAIN MENU" << endl;
    cout << "1. View Available Flights" << endl;
    cout << "2. Book a Flight" << endl;
    cout << "3. Manage Baggage" << endl;
    cout << "4. View Booking Details" << endl;
    cout << "5. Exit" << endl;
}

void viewFlights()
{
    cout << "\nAVAILABLE FLIGHTS" << endl;

    for (int i = 1; i <= 6; i++)
    {
        switch (i)
        {
        case 1:
            cout << "1. Cairo to Dubai - 5000 EGP" << endl;
            break;
        case 2:
            cout << "2. Cairo to London - 12000 EGP" << endl;
            break;
        case 3:
            cout << "3. Cairo to Riyadh - 4000 EGP" << endl;
            break;
        case 4:
            cout << "4. Cairo to Istanbul - 6500 EGP" << endl;
            break;
        case 5:
            cout << "5. Cairo to Madrid - 10000 EGP" << endl;
            break;
        case 6:
            cout << "6. Cairo to Amsterdam - 14000 EGP" << endl;
            break;
        }
    }
}

string getFlightName()
{
    switch (selectedFlight)
    {
    case 1:
        return "Cairo to Dubai";
    case 2:
        return "Cairo to London";
    case 3:
        return "Cairo to Riyadh";
    case 4:
        return "Cairo to Istanbul";
    case 5:
        return "Cairo to Madrid";
    case 6:
        return "Cairo to Amsterdam";
    default:
        return "Unknown";
    }
}

double calculateBaggageFee()
{
    double allowedWeight;

    if (travelClass == 1)
    {
        allowedWeight = 20;
    }
    else
    {
        allowedWeight = 30;
    }

    if (baggageWeight > allowedWeight)
    {
        return (baggageWeight - allowedWeight) * EXCESS_BAGGAGE_FEE;
    }

    return 0;
}

double calculateDiscount()
{
    if (passengerAge < 12)
    {
        return ticketPrice * CHILD_DISCOUNT;
    }

    return 0;
}

double calculateTotal()
{
    double discount = calculateDiscount();
    double baggageFee = calculateBaggageFee();

    finalTotal = ticketPrice - discount + baggageFee;

    return finalTotal;
}

void showInvoice()
{
    double discount = calculateDiscount();
    double baggageFee = calculateBaggageFee();

    calculateTotal();

    cout << fixed << setprecision(2);

    cout << "\nBOOKING INVOICE" << endl;
    cout << "Passenger Name: " << passengerName << endl;
    cout << "Passenger Age: " << passengerAge << endl;
    cout << "Flight: " << getFlightName() << endl;

    if (travelClass == 1)
    {
        cout << "Travel Class: Economy" << endl;
    }
    else
    {
        cout << "Travel Class: Business" << endl;
    }

    cout << "Ticket Price: " << ticketPrice << " EGP" << endl;
    cout << "Child Discount: " << discount << " EGP" << endl;
    cout << "Baggage Weight: " << baggageWeight << " KG" << endl;
    cout << "Extra Baggage Fee: " << baggageFee << " EGP" << endl;
    cout << "-------------------------------------" << endl;
    cout << "Final Total: " << finalTotal << " EGP" << endl;
    cout << "=====================================" << endl;
}

void bookFlight()
{
    int flightChoice;
    int classChoice;
    double basePrice = 0;

    cout << "\nFLIGHT BOOKING" << endl;

    viewFlights();

    cout << "0. Back to Main Menu" << endl;

    while (true)
    {
        flightChoice = readInt("Choose your flight: ");

        if (flightChoice == 0)
        {
            return;
        }

        if (flightChoice >= 1 && flightChoice <= 6)
        {
            break;
        }

        cout << "Invalid Flight Choice! Try again." << endl;
    }

    selectedFlight = flightChoice;

    switch (flightChoice)
    {
    case 1:
        basePrice = 5000;
        break;
    case 2:
        basePrice = 12000;
        break;
    case 3:
        basePrice = 4000;
        break;
    case 4:
        basePrice = 6500;
        break;
    case 5:
        basePrice = 10000;
        break;
    case 6:
        basePrice = 14000;
        break;
    }

    cout << "\nEnter Passenger Name: ";
    getline(cin, passengerName);

    while (passengerName.empty())
    {
        cout << "Name cannot be empty. Enter Passenger Name: ";
        getline(cin, passengerName);
    }

    while (true)
    {
        passengerAge = readInt("Enter Passenger Age: ");

        if (passengerAge >= 1 && passengerAge <= 120)
        {
            break;
        }

        cout << "Invalid Age! Enter an age between 1 and 120." << endl;
    }

    cout << "\nTRAVEL CLASS" << endl;
    cout << "1. Economy" << endl;
    cout << "2. Business" << endl;
    cout << "0. Cancel Booking" << endl;

    while (true)
    {
        classChoice = readInt("Choose Travel Class: ");

        if (classChoice == 0)
        {
            cout << "Booking Cancelled." << endl;
            return;
        }

        if (classChoice == 1 || classChoice == 2)
        {
            break;
        }

        cout << "Invalid Choice! Try again." << endl;
    }

    travelClass = classChoice;

    if (travelClass == 1)
    {
        ticketPrice = basePrice;
    }
    else
    {
        ticketPrice = basePrice * 1.8;
    }

    baggageWeight = readDouble("\nEnter Baggage Weight in KG: ");

    bookingExists = true;

    showInvoice();

    cout << "\nBooking Completed Successfully!" << endl;
}

void manageBaggage()
{
    if (!bookingExists)
    {
        cout << "\nYou must book a flight first!" << endl;
        return;
    }

    cout << "\nBAGGAGE MANAGEMENT" << endl;

    if (travelClass == 1)
    {
        cout << "Allowed Baggage: 20 KG" << endl;
    }
    else
    {
        cout << "Allowed Baggage: 30 KG" << endl;
    }

    cout << "Current Baggage Weight: " << baggageWeight << " KG" << endl;
    cout << "Excess Baggage Fee: " << EXCESS_BAGGAGE_FEE << " EGP per KG" << endl;

    cout << "\n0. Back to Main Menu" << endl;

    double newWeight = readDouble("Enter New Baggage Weight: ");

    if (newWeight == 0)
    {
        return;
    }

    baggageWeight = newWeight;

    cout << "\nBaggage Updated Successfully!" << endl;
    cout << "Extra Baggage Fee: " << calculateBaggageFee() << " EGP" << endl;

    showInvoice();
}

void viewBookingDetails()
{
    if (!bookingExists)
    {
        cout << "\nNo Booking Found!" << endl;
        cout << "Please book a flight first." << endl;
        return;
    }

    cout << "\nBOOKING DETAILS" << endl;

    cout << "Passenger Name: " << passengerName << endl;
    cout << "Passenger Age: " << passengerAge << endl;
    cout << "Flight: " << getFlightName() << endl;

    if (travelClass == 1)
    {
        cout << "Travel Class: Economy" << endl;
    }
    else
    {
        cout << "Travel Class: Business" << endl;
    }

    cout << "Ticket Price: " << ticketPrice << " EGP" << endl;
    cout << "Baggage Weight: " << baggageWeight << " KG" << endl;
    cout << "Extra Baggage Fee: " << calculateBaggageFee() << " EGP" << endl;

    cout << "Final Total: " << calculateTotal() << " EGP" << endl;
    cout << "Booking Status: Confirmed" << endl;
}

int main()
{
    int choice;

    welcome();

    do
    {
        showMenu();

        choice = readInt("\nEnter Your Choice: ");

        switch (choice)
        {
        case 1:
            viewFlights();
            break;

        case 2:
            bookFlight();
            break;

        case 3:
            manageBaggage();
            break;

        case 4:
            viewBookingDetails();
            break;

        case 5:
            cout << "\nThank you for using Smart Airport!" << endl;
            break;

        default:
            cout << "\nInvalid Menu Choice! Please try again." << endl;
        }

    } while (choice != 5);

    return 0;
}