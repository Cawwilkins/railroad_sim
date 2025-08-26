/**********************************************************************
** File:      Stop.cpp
** Project:   CMSC 202 Project 3, Fall 2024
** Author:    Christian Wilkins
** Date:      10/31/2024
** Section:   11
** E-mail:    cwilkin2@umbc.edu
**
** This file contains the function definitions of the stop class
** member functions. It constructs the Stop and has its corresponding
** mutator and accessor functions.
**
**
***********************************************************************/


#include "Line.h"
#include "Metro.h"
#include "Passenger.h"
#include "Stop.h"


// Stop - Default constructor
// Constructor to make Stop
Stop::Stop()
{
}


// Stop - Overloaded Constructor
// Constructor to make Stop given the number and name
Stop::Stop(int number, string name)
{
  m_number = number;
  m_name = name;
  m_next = nullptr;
}


// GetNumber()
// Returns index of Stop
int Stop::GetNumber()
{
  return m_number;
}


// GetName()
// Returns name of Stop
string Stop::GetName()
{
  return m_name;
}


// GetNext()
// Returns the next Stop in the linked list
Stop* Stop::GetNext()
{
  return m_next;
}


// SetNext()
// Sets the next Stop after the current one
void Stop::SetNext(Stop* newStop)
{
  m_next = newStop;
}
