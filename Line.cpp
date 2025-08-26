/**********************************************************************
** File:      Line.cpp
** Project:   CMSC 202 Project 3, Fall 2024
** Author:    Christian Wilkins
** Date:      10/31/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the line class
** member functions. It constructs the line and has its
** corresponding mutator and accessor functions. This also includes
** the AddStop fucntion to create new nodes in the linked list,
** PrintLineDetails to display the the details of each stop in the
** in a given line, and CalculateDistance to calculate the number of
** stops between two stops.
**
**
***********************************************************************/


#include "Passenger.h"
#include "Line.h"
#include "Stop.h"


// Line - Default Constructor
// Default constructor to make a new Line
Line::Line()
{
  m_head = nullptr;
  m_tail = nullptr;
  m_totalStops = 0;
  m_lineName = nullptr;
}


// Line - Overloaded Constructor
// Overloaded constructor to make the Line given the name
Line::Line(string line)
{
  m_head = nullptr;
  m_tail = nullptr;
  m_totalStops = 0;
  m_lineName = line;
}


// ~Line Destructor
// Dealocates any memory in use by the Line class
Line::~Line()
{
  // When the head = nullptr, the list will be be fully de-allocated
  // Loop until the list is fully de-allocated
  while (m_head != nullptr)
  {
    
    // If m_head and m_tail are the same, de-allocate m_tail
    if (m_head == m_tail)
    {
	m_tail = nullptr;
    }

    // New stop to be the placeholder for m_head
    Stop* temp = m_head;
    
    // Shift m_head to be the next stop
    m_head = m_head->GetNext();
    
    // Delete the previous m_head
    delete temp;
    
    m_totalStops--;
  }

  // After list is fully de-allocated, set everything equal to 0 or nullptr
  m_head = nullptr;
  m_tail = nullptr;
  m_totalStops = 0;
}


// GetLineName
// Returns the name of the line
string Line::GetLineName()
{
  return m_lineName;
}


// AddStop
// Creates and adds a new stop to the end of the line with the given index and name
void Line::AddStop(int stopNum, string name)
{
  Stop *newStop = new Stop(stopNum, name);  // New stop node that takes the stopNum and name as parameters

  // If there are no other stops, make this stop m_head
  if (m_totalStops == 0)
  {
    m_head = newStop;
    m_totalStops++;
  }

  // If there is one stop, make this stop m_tail and connect the two
  else if (m_totalStops < 2)
  {
    m_tail = newStop;
    m_head->SetNext(newStop);
    m_totalStops++;
  }

  // If there is more than one stop, connect the new stop to the line and make it the new m_tail
  else
  {
    m_tail->SetNext(newStop);
    m_tail = newStop;
    m_totalStops++;
  }
}


// PrintLineDetails
// Displays each stop and which line they belong to
void Line::PrintLineDetails()
{
  // Check if the line is populated
  if (m_totalStops == 0)
  {
    cout << "Empty line" << endl;
  }

  // Increment through the line and print the details of each stop
  else
  {
    Stop *temp = m_head; // Temporary variable to increment through the list

    // Iterate until temp is at the end of the list
    while (temp != nullptr)
    {
      cout << temp->GetNumber() << ". " << temp->GetName() << " (" << GetLineName() << ")" << endl;
      temp = temp->GetNext();
    }
    
    delete temp;
  }
}


// CalculateDistance
// Given the start and end locations, calculates the number of stops between the start and end
int Line::CalculateDistance(string start, string end)
{
  size_t found;             // For whether the string was found or not
  Stop *temp = m_head;      // Temp variable to iterate through list for the start location
  Stop *newTemp = m_head;   // Temp variable to interate through list for end location
  int startIndex = 0;       // The index of the start location
  int endIndex = 0;         // The index of the end location
  int distance = 0;         // The distance between both locations

  // Iterate until temp is at the end of the list (start location)
  while (temp != nullptr)
  {
    found = temp->GetName().find(start);

    // If the variable is found, store that stop's index as the start location
    if (found != string::npos)
    {
      startIndex = temp->GetNumber(); 
      temp = temp->GetNext();
    }

    else
    {
      temp = temp->GetNext();
    }
  }

  // Iterate until temp is at the end of the list (end location)
  while (newTemp != nullptr)
  {
    found = newTemp->GetName().find(end);

    // If the variable is found, store that stop's index as the end location
    if (found != string::npos)
    {
      endIndex = newTemp->GetNumber();
      newTemp = newTemp->GetNext();
    }
    
    else
    {
      newTemp = newTemp->GetNext();
    }
  }

  // Distance has to include an extra stop for the beginning stop
  distance = endIndex-startIndex + 1;
  
  delete temp;
  delete newTemp;
  
  return distance;
}

