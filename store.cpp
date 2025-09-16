/*
Name: Conner Smith
Section: 04
Date: 10/24
*/
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include "store.h"

using namespace std;

//constructor
Store::Store()
{
  maxsize = 5;
  currentSize = 0;
  cash = 0;
  inventory = new Book[maxsize];                //dynamically allocate room
}
//destructor
Store::~Store()
{
  delete [] inventory;
}
//passes from Menu function "addBook"
void Store::Insert(const Book& bookOne)         //passes in a Book
{
  if(currentSize == maxsize)                    //if no room
    Grow();                                     //grow inventory

  //set book at next index in inventory array (ADD IT)
  inventory[currentSize++].Set(bookOne.GetTitle(), bookOne.GetAuthor(),
      bookOne.GetGenre(), bookOne.GetPrice());
}
//to grow inventory
void Store::Grow()
{
  if((currentSize + 5) > maxsize)               //increase maxsize if needed
  {
    ++maxsize;
    Book * newlist = new Book[maxsize];         //make new Dynamic array

    for(int i = 0; i < currentSize; i++)        //copy old inventory over
      newlist[i] = inventory[i];

    delete [] inventory;                        //delete old inventory
    inventory = newlist;                        //set familiar pointer
  }
}
//display the inventory
void Store::Show()
{
  if(currentSize == 0)
  {
    cout << "The inventory is empty.\n";
    return;
  }
  for(int i = 0; i < currentSize; i++)
  {
    inventory[i].Display();                     //passes to Book
  }                                             // and print it
  cout << "There are " << currentSize << " books in inventory. \n";
  cout << "The current ammount in the cash register is: $" << cash << "\n";
}
//set register amount at beginning of Menu
void Store::setCash(double amount)
{
  if(amount >= 0)                                    //if its positive
    cash = amount;                                   //set it
}
//return amount of money in register (as double)
double Store::GetCash()
{
  return cash;
}
//return numBooks in inventory
int Store::GetCurrentSize()
{
  return currentSize;
}
//shrink inventory
void Store::Shrink()
{
  currentSize--;                                  //sold book, curntsz--
  if((maxsize - 5) > currentSize)                 //if(max is more than
    maxsize--;                                    //5 larger) shrink it
}
//function to delete Book & add its price to register
void Store::Sell(const char * t)
{
  if(LookUp(t) != -1)                             //if book found
  {
    cash = cash + inventory[LookUp(t)].GetPrice(); //update register
    for(int i = LookUp(t); i < currentSize; i++)
    {
      inventory[i] = inventory[i + 1];
    }                                             //pass to Store function to
    Shrink();                                     //shrink inventory
  }
}
//function to search inventory for title
int Store::LookUp(const char * t)
{
  for(int i = 0; i < currentSize; i++)
  {
    if(strcmp(inventory[i].GetTitle(), t) == 0)       //if book title = parameter
      return i;                                  //return its address
  }
      return -1;                                 //else return -1
}
//to search for author name
void Store::LookUpAuthor(const char * t)
{
  int j = 0;
  for(int i = 0; i < currentSize; i++)           //search all books
  {
    if(strcmp(inventory[i].GetAuthor(), t) == 0)      //if match, print
    {
      inventory[i].Display();
      j++;                                       //counter
    }
  }
  if(j == 0)                                     //if no author found
  {
    cout << "No books by that Title. \n";
    cout << "No books by that Author. \n";
  }
}
//passes in from Menu, into Store, then to Book
void Store::Print(const char * t)
{
  inventory[LookUp(t)].Display();                 //LookUp(t) return index
}                                                 //print book at that index
//obviously, search for genre match
void Store::SearchGenre(char g) const
{
  int j = 0;                                      //counter for numBooks
  double sum = 0;                                 //to hold $$ & display
  if(g == 'f' || g == 'F')                        //if user types f
  {
    for(int i = 0; i < currentSize; i++)
    {                                             //loop to check if inventory
      if(inventory[i].GetGenre() == FICTION)      //has any books of FICTION
      {
        inventory[i].Display();                   //if it does, display it
        j++;                                      //increment b/c found book
        sum = sum + inventory[i].GetPrice();      //update sum w/ price
      }
    }
    if(j == 0)                                    //if no FICTION...
      cout << "There are no books of that genre in the inventory.\n";

    cout << "There are " << j << " books in this genre\n";
    cout << "The sum price of the books is $"<< sum << "\n";
  }
  else if(g == 'm' || g == 'M')                   //if user types m
  {
    for(int i = 0; i < currentSize; i++)
    {
      if(inventory[i].GetGenre() == MYSTERY)      //check every book
      {
        inventory[i].Display();                   //if found, display
        j++;                                      //increment count
        sum = sum + inventory[i].GetPrice();      //update sum
      }
    }
    if(j == 0)                                    //if no MYSTERY
      cout << "There are no books of that genre in the inventory.\n";

    cout << "There are " << j << " books in this genre\n";
    cout << "The sum price of the books is $"<< sum << "\n";
  }
  else if(g == 's' || g == 'S')                   //if user types s
  {
    for(int i = 0; i < currentSize; i++)          //search all books
    {
      if(inventory[i].GetGenre() == SCIFI)        //if match
      {
        inventory[i].Display();                   //display Book
        j++;                                      //increment count
        sum = sum + inventory[i].GetPrice();
      }
    }
    if(j == 0)                                   //if no SCIFI
      cout << "There are no books of that genre in the inventory.\n";

    cout << "There are " << j << " books in this genre\n";
    cout << "The sum price of the books is $"<< sum << "\n";
  }
  else if(g == 'c' || g == 'C')                   //if user types c
  {
    for(int i = 0; i < currentSize; i++)           //search all books
    {
      if(inventory[i].GetGenre() == COMPUTER)     //if match
      {
        inventory[i].Display();                   //display Book
        j++;                                      //increment count
        sum = sum + inventory[i].GetPrice();      //update sum
      }
    }
    if(j == 0)                                  //if no COMPUTER
      cout << "There are no books of that genre in the inventory.\n";

    cout << "There are " << j << " books in this genre\n";
    cout << "The sum price of the books is $"<< sum << "\n";
  }
  else
    cout << "That genre wasn't found. \n";
}
void Store::BubbleSortT()
{
  for(int i = 0; i < currentSize; i++)
  {
    for(int j = 0; j < currentSize - i - 1; j++)
    {
      if(strcmp(inventory[j].GetTitle(), inventory[j + 1].GetTitle()) > 0)
      {
        Book newbook = inventory[j];
        inventory[j] = inventory[j + 1];
        inventory[j + 1] = newbook;
      }
    }
  }
}
void Store::BubbleSortA()
{
  for(int i = 0; i < currentSize; i++)
  {
    for(int j = 0; j < currentSize - i - 1; j++)
    {
      if(strcmp(inventory[j].GetAuthor(), inventory[j + 1].GetAuthor()) > 0)
      {
        Book newbook = inventory[j];
        inventory[j] = inventory[j + 1];
        inventory[j + 1] = newbook;
      }
    }
  }
}
