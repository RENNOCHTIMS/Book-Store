/*
Name: Conner Smith
Section: 04
Date: 10/24
*/
#include "book.h"

class Store
{
public:
  //Constructor
  Store();
  //Destructor
  ~Store();

  //Getters
  void Show();
  void Display();
  double GetCash();
  int GetCurrentSize();
  int LookUp(const char * t);
  void SearchGenre(char g) const;
  void LookUpAuthor(const char * t);

  //Setters
  void setCash(double a);
  void Insert(const Book& bookOne);
  void Print(const char * t);

  //Manipulators
  void Shrink();
  void BubbleSortA();
  void BubbleSortT();
  void Sell(const char * t);


private:
  double cash;
  Book * inventory;
  int maxsize;
  int currentSize;
  void Grow();
};
