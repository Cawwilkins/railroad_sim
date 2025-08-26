/**********************************************************************
** File:      Passenger.cpp
** Project:   CMSC 202 Project 3, Fall 2024
** Author:    Christian Wilkins
** Date:      10/31/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the passenger class
** member functions. It constructs the passenger and has its
** corresponding mutator and accessor functions. This also includes
** the Display Passengers fucntion to display the attributes of each
** passenger in a given line. 
**
**
***********************************************************************/


#include "Passenger.h"
#include "Line.h"
#include "Metro.h"
#include "Stop.h"


// Passenger - Default Constructor
// Constructor to make Passenger
Passenger::Passenger()
{
  m_number = 0;
  m_line = "line";
  m_startLocation = "start";
  m_finalDestination = "end";
}


// Passenger - Overloaded constructor
// Constructor to make Passenger given the year, title, author, and score
Passenger::Passenger(int index, string line, string start, string end)
{
  m_number = index;
  m_line = line;
  m_startLocation = start;
  m_finalDestination = end;
}


// GetNumber
// Returns the index of the passenger
int Passenger::GetNumber()
{
  return m_number;
}


// GetLine
// Returns the line the passenger belongs to
string Passenger::GetLine()
{
  return m_line;
}


// GetStartLocation
// Returns the starting location of the passenger
string Passenger::GetStartLocation()
{
  return m_startLocation;
}


// GetFinalDestination
// Returns the final destination of the passenger
string Passenger::GetFinalDestination()
{
  return m_finalDestination;
}


// DisplayPassenger
// Displays the member variables of the function (by calling the corresponding member functions)
void Passenger::DisplayPassenger()
{
  //GetLine isnt needed because DisplayPassenger will be called for every line
  cout << "Passenger " << GetNumber() << ": " << GetStartLocation() << " to " << GetFinalDestination() << endl; 
}
