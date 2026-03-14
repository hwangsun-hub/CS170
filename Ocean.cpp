/*!
\file      Ocean.cpp
\par       CS170 Assignment 1
\author    YOUR NAME (YOUR.EMAIL@digipen.edu)
\date      DD-MM-YYYY
\par       Course: CS170
\copyright Copyright (C) 2026 DigiPen Institute of Technology

\brief This file contains the implementation of the following functions for the 
         WarBoats assignment:
           + CreateOcean
           + DestroyOcean
           + TakeShot
           + PlaceBoat
           + GetShotStats
           + DumpOcean

         Hours spent on this assignment: 9000

         Specific portions that gave you the most trouble:
           - If this was all easy, just say NONE
           - Otherwise, please fill this out!
*/

#include "WarBoats.h"
#include "Ocean.h"
#include <iostream> // cout, endl
#include <iomanip>  // setw

namespace CS170
{
  namespace WarBoats
  {
    const int BOAT_LENGTH = 4;  //!< Length of a boat
    const int HIT_OFFSET = 100; //!< Add this to the boat ID


    /*
     * ALL STUDENT IMPLEMENTATION GOES HERE 
     */

 Ocean* CreateOcean(int num_boats, int x_quadrants, int y_quadrants) {
     Ocean* ocean = new Ocean;
     ocean->num_boats = num_boats;
     ocean->x_quadrants = x_quadrants;
     ocean->y_quadrants = y_quadrants;
     ocean->boats = new Boat[num_boats];
     ocean->stats.hits = 0;
     ocean->stats.misses = 0;
     ocean->stats.duplicates = 0;
     ocean->stats.sunk = 0;

     ocean->grid = new int[x_quadrants * y_quadrants];
     //Array Initialization
     for (int i = 0; i < x_quadrants * y_quadrants; i++) {
         ocean->grid[i] = 0;
     }
     return ocean;

 }

void DestroyOcean(Ocean* theOcean) {
    delete[] theOcean->Boat;
    delete[] theOcean->grid;
    delete theOcean;
}

ShotResult TakeShot(Ocean& ocean, const Point& coordinate) {
    
}
BoatPlacement PlaceBoat(Ocean& ocean, const Boat& boat) {
    // IF the Boat is out of the ocean
    switch (boat.orientation)
    {
    case CS170::WarBoats::oHORIZONTAL:
        if ( (boat.position.x < 0 || boat.position.x + BOAT_LENGTH >= ocean.x_quadrants) ||
             (boat.position.y < 0 || boat.position.y >= ocean.y_quadrants) )
        {
            return bpREJECTED;
        }
        break;
    case CS170::WarBoats::oVERTICAL:
        if ((boat.position.x < 0 || boat.position.x >= ocean.x_quadrants) ||
            (boat.position.y < 0 || boat.position.y + BOAT_LENGT >= ocean.y_quadrants))
        {
            return bpREJECTED;
        }
        break;
    default:
        break;
    }

    // IF the Boat is overlap
    const int BoatPosGrid = boat.position.y * ocean.x_quadrants + boat.position.x;

    
}

ShotStats GetShotStats(const Ocean& ocean) {
    
}



    /******************************************************************************/
    /*!
      \brief
        Prints the grid (ocean) to the screen.
      
      \param ocean
        The Ocean to print
      
      \param field_width
        How much space each position takes when printed.
      
      \param extraline
        If true, an extra line is printed after each row. If false, no extra
        line is printed.
        
      \param showboats
        If true, the boats are shown in the output. (Debugging feature)
    */
    /******************************************************************************/
    void DumpOcean(const CS170::WarBoats::Ocean &ocean,
                                    int field_width, 
                                    bool extraline, 
                                    bool showboats)
    {
        // For each row
      for (int y = 0; y < ocean.y_quadrants; y++)
      {
          // For each column
        for (int x = 0; x < ocean.x_quadrants; x++)
        {
             // Get value at x/y position
          int value = ocean.grid[y * ocean.x_quadrants + x];
    
            // Is it a boat that we need to keep hidden?
          if ( (value > 0) && (value < HIT_OFFSET) && (showboats == false) )
            value = 0;
    
          std::cout << std::setw(field_width) << value;
        }
        std::cout << std::endl;
        if (extraline)
          std::cout << std::endl;
      }
    }

  } // namespace WarBoats
} // namespace CS170
