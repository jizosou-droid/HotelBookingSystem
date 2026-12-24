#ifndef REVIEW_H
#define REVIEW_H
#include <string>
using namespace std;
class Review {
private:
    string username, hotelID, comment;
    int roomNumber, rating;
public:
    Review();
    Review(string u,string h,int r,int star,string c);
    string getUsername() const;
    string getHotelID() const;
    string getComment() const;
    int getRoomNumber() const;
    int getRating() const;
    void display() const;
};
#endif
