/**********************************************************************
** File:      Metro.cpp
** Project:   CMSC 202 Project 3, Fall 2024
** Author:    Christian Wilkins
** Date:      10/31/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the Metro class
** member functions. It constructs the Metro and has LoadLines to 
** load the lines from a file and LoadPasses to load the passengers 
** from a file. This also contains the MainMenu which is the main loop
** and DisplayLines and DisplayPasses to display the elements of the
** vectors. Lastly, it also has CalcEarnings to calculate each lines'
** earnings and LineToIndex to assist with that. 
**
**
***********************************************************************/


#include "Passenger.h"
#include "Line.h"
#include "Metro.h"
#include "Stop.h"


// Metro - Default Constructor
// Default constructor to make new Metro
Metro::Metro()
{
  m_fileLines = "string";
  m_filePass = "string";
}


// Metro - Overloaded Constructor
// Creates new metro given the filename for the line and passenger files 
Metro::Metro(string fileLine, string filePass)
{
  // Initializing m_fileLines with the file containting the lines
  m_fileLines = fileLine;

  // Initializing m_filePass with the the file containing the passengers
  m_filePass = filePass;

  // Loading the lines from m_fileLines into m_lines
  LoadLines();

  // Loading the passengers from m_filePass into m_passengers 
  LoadPasses();

  // Calling the main game loop
  MainMenu();
}


// Metro - Destructor
// De-allocates any remaining memory in use by Metro
Metro::~Metro()
{
  //Iterate through m_lines and delete the line at the given index
  for (unsigned int it = 0; it<NUM_LINES; it++)
  {
    delete m_lines[it];
  }

  //Iterate through m_passengers and delete the passenger at the given index
  for (unsigned int hi = 0; hi < (m_passengers.size()); hi++)
  {
    delete m_passengers[hi];
  }
}


// LoadLines
// Loads m_lines with the lines from m_fileLines
void Metro::LoadLines()
{
  const int INDEX = 0;         // Index of index data point
  const int LINE = 1;          // Index of line data point
  const char DELIMETER = ',';  // Delimiter for getline

  string temp;                 // Temporary variable for getline
  int tempIndex;               // Variable to temporarily store the index of the next stop
  int comp = 0;                // Variable for index comparison
  string temp2;                // Second temporary variable for the last data point of each line
  string tempName;             // Variable to temporarily store the name of the next stop
  string lineOne;              // Name of the first line
  string lineTwo;              // Name of the second line
  string lineThree;            // Name of the third line
  string lineFour;             // Name of the fourth line
  string lineFive;             // Name of the fifth line
  string lineSix;              // Name of the sixth line
  bool firstLoop = true;       // To confirm if it is the first loop or not
  ifstream lineFile;           // To later open the file
  int dataIncr = 0;            // To inrement the current data index
  int indexIncr = 0;           // To increment the current datapoint
  int lineIncr = 0;            // To increment current line index

  
  lineFile.open(m_fileLines);
  
  // dataIncr will increment to tell which piece of data it should be taking in
  // Loads the file
  while (getline(lineFile, temp, DELIMETER))
  {
    if (dataIncr == INDEX)
    {
      // if it is not the first loop then it checks to see if the index is '1' and if so
      // increments to the next line
      if (firstLoop == false)
      {
	temp2 = temp;
	if (stoi(temp2))
	{
	  comp = stoi(temp2);
	  if (comp == 1)
	  {
	    lineIncr++;
	    comp = 0;
	  }
	}
      }  
      dataIncr++;
     }

    // Checks if if second datapoint line name will be loaded on this increment
    else if (dataIncr == LINE)
    {
      // Checks the lineIncr and sets the name of the corresponding line to the temp var
      if (lineIncr == 0)
      {
	lineOne = temp;
      }
      else if (lineIncr == 1)
      {
	lineTwo = temp;
      }
      else if (lineIncr == 2)
      {
	lineThree = temp;
      }
      else if (lineIncr == 3)
      {
	lineFour = temp;
      }
      else if (lineIncr == 4)
      {
	lineFive = temp;
      }
      else if (lineIncr == 5)
      {
        lineSix = temp;
      }

      dataIncr++;

      // Only three data points in this file, the next delimiter would be the newline char
      getline(lineFile, temp2, '\n');

      // Reset the data increment
      dataIncr = 0;
      
      // Move the index forward
      indexIncr++;

      // Confirm that the firstLoop is now false
      firstLoop = false;
    }
  }
  lineFile.close();

  // Create all six lines and add them to the m_lines vector
  Line *firstLine = new Line(lineOne);
  m_lines.push_back(firstLine);
  Line *secondLine = new Line(lineTwo);
  m_lines.push_back(secondLine);
  Line *thirdLine = new Line(lineThree);
  m_lines.push_back(thirdLine);
  Line *fourthLine = new Line(lineFour);
  m_lines.push_back(fourthLine);
  Line *fifthLine = new Line(lineFive);
  m_lines.push_back(fifthLine);
  Line *sixthLine = new Line(lineSix);
  m_lines.push_back(sixthLine);

  // Reset the incrementing variables
  dataIncr = 0;
  lineIncr = 0;
  indexIncr = 0;
  firstLoop = true;
  
  // Loading the file
  lineFile.open(m_fileLines);
  
  while (getline(lineFile, temp, DELIMETER))
  {
    // Checks if the first datapoint index will be loaded on this increment
    if (dataIncr == INDEX)
    {
      temp2 = temp;

      // if it is not the first loop then it checks to see if the index is '1' and if so
      // increments to the next line
      if (firstLoop == false)
      {
	if (stoi(temp2))
	{
	  comp = stoi(temp2);
          if (comp == 1)
	  {
	    lineIncr++;
            comp = 0;
          }
        }
      }
      
      // Store the index to later make the stop
      tempIndex = stoi(temp2);

      dataIncr++;
     }

    // Checks if if second datapoint line name will be loaded on this increment
    else if (dataIncr == LINE)
    {
      dataIncr++;
      getline(lineFile, temp2, '\n');

      //Sets temp name for later use
      tempName = temp2;

      //New stop with the stored index and name
      m_lines[lineIncr]->AddStop(tempIndex, tempName);

      // Reset the data increment
      dataIncr = 0;

      // Move to next index
      indexIncr++;
      firstLoop = false;
    }
  }
  lineFile.close();
}


// LoadPasses
// Load the m_passengers with the information from m_filePass
void Metro::LoadPasses()
{
  const int INDEX = 0;              // Index of index data point
  const int LINE = 1;               // Index of line data point
  const int FIRST_STOP = 2;         // Index of name data point
  const char DELIMETER = ',';       // Delimiter for getline


  string temp;                      // Temp variable for getline
  int tempIndex;                    // Temp variable to store the index
  string tempLine;                  // Variable to temporarily store the Start location
  string tempStart;                 // Variable to temporarily store the Start location
  string tempEnd;                   // Variable to temporarily store the End loacation
  string temp2;
  ifstream passFile;
  int dataIncr = 0;

  //Loading the file
  passFile.open(m_filePass);
  while (getline(passFile, temp, DELIMETER))
  {
    
    //Loading and storing the index
    if (dataIncr == INDEX)
    {
      tempIndex = stoi(temp);
      dataIncr++;
    }

    // Loading and storing the line name
    else if (dataIncr == LINE)
    {
      tempLine = temp;
      dataIncr++;
    }

    // Loading and storing the first stop location
    else if (dataIncr == FIRST_STOP)
    {
      tempStart = temp;
      dataIncr++;
      
      //Next delimiter is a newline because this is the last datapoint in the file
      getline(passFile, temp2, '\n');
      tempEnd = temp2;

      //Create a new passenger with the stored information
      Passenger *newPass = new Passenger(tempIndex, tempLine, tempStart, tempEnd);
      m_passengers.push_back(newPass);
      dataIncr = 0;
    }
  }
  passFile.close();
}


// LineToIndex
// Returns the index of the given line name
int Metro::LineToIndex(string name)
{ 
  size_t found;                   // Variable to determine if the name has been found or not

  // Iterate through all of m_lines
  for (unsigned int it = 0; it < (m_lines.size()); it++)
  {
    found = m_lines[it]->GetLineName().find(name);

    //If found, return the index of the found line
    if (found != string::npos)
    {
        return it;
    }
  }
  return 0;
}

  
// MainMenu
// Main game loop
void Metro::MainMenu()
{
  int userChoice = 0;             // Stores the user's choice

  cout << endl;
  cout << "**********************************" << endl;
  cout << "Welcome to the Washington DC Metro" << endl;

  // Loop until user chooses four
  while (userChoice != 4)
  {
    cout << "What would you like to do?:" << endl;
    cout << "1. Display Lines" << endl;
    cout << "2. Display Passengers by Line" << endl;
    cout << "3. Calculate Earnings by Line" << endl;
    cout << "4. Exit" << endl;
    cin >> userChoice;

    // Display lines if user chooses 1
    if (userChoice == 1)
    {
      DisplayLines();
    }

    // Display passengers if user chooses 2
    else if (userChoice == 2)
    {
      DisplayPassengers();
    }

    // Calculate the line earnings if user chooses 3
    else if (userChoice == 3)
    {
      CalcEarnings();
    }
  }
  cout << "Thank you for using the Metro" << endl; 
}


// DisplayLines
// Displays all of the stops of each line
void Metro::DisplayLines()
{
  cout << endl;

  // Iterates through m_lines
  for (int i = 0; i<NUM_LINES; i++)
  {
    cout << endl;
    cout << "**" << m_lines[i]->GetLineName() << " Line Stops**" << endl;

    // Calls PrintLineDetails to give the information about the line
    m_lines[i]->PrintLineDetails();
  }
}


// DisplayPassengers
// Displays every passenger based on their line
void Metro::DisplayPassengers()
{
  size_t found;                  // Variable to check if the requested string has been found

  // Loop through m_lines
  for (unsigned int hi = 0; hi < (m_lines.size()); hi++)
  {
    cout << endl; 
    cout << "*** " << m_lines[hi]->GetLineName() << " Line ***" << endl;
    cout << "Passengers:" << endl;

    // Loop through m_passengers
    for (unsigned int it = 0; it < (m_passengers.size()); it++)
    {
      found = m_passengers[it]->GetLine().find(m_lines[hi]->GetLineName());

      // If the line name is found, in the passenger's info, display them
      if (found != string::npos)
      {
	m_passengers[it]->DisplayPassenger();
      }
    }  
  }
}


// CalcEarnings
// Calculates each line's earnings based on number of stops and flat rate per stop
void Metro::CalcEarnings()
{
  double cost = 0;           // Total cost
  double costOfPass = 0;     // Cost of specific passenger
  int totalStops = 0;        // Total number of stops
  int currStops = 0;         // Temporary variable to hold the current number of stops

  // Loop through each line
  for (unsigned int it = 0; it <NUM_LINES; it++)
  {
    cout << "**" << m_lines[it]->GetLineName() << " Line Earnings**" << endl;

    // Loop through each passenger
    for (unsigned int hi = 0; hi < (m_passengers.size()); hi++)
    {

      // If the passenger shares the same index as the current line
      if (LineToIndex(m_passengers[hi]->GetLine()) == LineToIndex(m_lines[it]->GetLineName()))
      {

	// Calls calculate distance to calculate the number of stops of that passenger at that line
	currStops = m_lines[it]->CalculateDistance(m_passengers[hi]->GetStartLocation(), m_passengers[hi]->GetFinalDestination());

	// Mulitply by flat rate per stop
	costOfPass = PER_STOP * currStops;

	// Increment cost by cost of each passenger
	cost = cost + costOfPass;

	// Increment total stops by currstops
	totalStops = totalStops + currStops;
      }
    }

    // Display the total cost per line and stops
    cout.precision(2);
    cout << "$" << fixed << cost << endl;
    cout << "Total stops: " << totalStops << endl;
    cost = 0;
    totalStops = 0;
  }
}

