/*
Name: Conner Smith
Section: 04
Date: 10/24
*/
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cctype>
#include "book.h"

using namespace std;

Book::Book()
{
  //initialize all to null
  for(int i = 0; i < 31; i++)
    title[i] = '\0';
  for(int j = 0; j < 21; j++)
    author[j] = '\0';
  //default genre
  type = FICTION;
  //default price
  price = 0.0;
}
void Book::Set(const char* t, const char* a, Genre g, double p)
{
  //set title member data to parameter
  for(int i = 0; i < 30; i++)
    if(t[i] != '\0')
      title[i] = t[i];
  //set author member data to parameter
  for(int i = 0; i < 20; i++)
    if(a[i] != '\0')
      author[i] = a[i];

  type = g;                              //set member genre to parameter
  price = p;                             //set member price to parameter
}
const char* Book::GetTitle() const
{
  return title;
}
const char* Book::GetAuthor() const
{
  return author;
}
Genre Book::GetGenre() const
{
  switch(type)
  {
    case FICTION:
    {
      return FICTION;                   //returns 0
      break;
    }
    case MYSTERY:
    {
      return MYSTERY;                   //returns 1
      break;
    }
    case SCIFI:
    {
      return SCIFI;                     //return 2
      break;
    }
    case COMPUTER:
    {
      return COMPUTER;                  //return 3
      break;
    }
  }
}
double Book::GetPrice() const
{
  //returns member data
  return price;
}
void Book::Display() const
{
  int j = 30;                           //for spacing
  for(int i = 0; i < 30; i++)
  {
    if(title[i] != '\0')                //while its "something"
    {
      cout << title[i];
     j--;                               //decrement
    }
    else
      i = 35;                           //to exit loop
  }
  do
  {
   cout << ' ';                        //once out of loop, print this many
   j--;                                //more spaces until j = 0
  } while(j > 0);

  int k = 30;                           //same for author
  for(int i = 0; i < 20; i++)
  {
    if(author[i] != '\0')
    {
      cout << author[i];
      k--;
    }
    else
      i = 30;                          //to break loop
  }
  do
  {
   cout << ' ';
   k--;
  } while(k > 0);

  switch (type)                         //to output a string
  {
    case FICTION:
      cout << "Fiction    ";
      break;
    case MYSTERY:
      cout << "Mystery    ";
      break;
    case SCIFI:
      cout << "Scifi      ";
      break;
    case COMPUTER:
      cout << "Computer   ";
      break;
  }

  cout << setprecision(2) << fixed;
  if(price < 10)                        //for $ spacing, if price = 2
    cout << "$ " << price;              //print $ 2
  else                                  //if price = 10, print $10
    cout << "$" << price;

  cout << "\n";
}
