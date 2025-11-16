#ifndef FIGURE_H
#define FIGURE_H

#include <iostream>

class Figure
{
    public:

    virtual ~Figure() = default;

    virtual std::pair<double, double> center() const = 0;

    virtual operator double() const = 0;

    virtual bool operator==(const Figure& other) const = 0;

    virtual Figure& operator=(const Figure& other) = 0;
    virtual Figure& operator=(Figure&& other) noexcept = 0;

    friend std::ostream& operator<<(std::ostream& os, const Figure& fig);
    friend std::istream& operator>>(std::istream& is, Figure& fig);

    protected:

    virtual void print(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;

};

inline std::ostream& operator<<(std::ostream& os, const Figure& fig) {
    fig.print(os);
    return os;
}

inline std::istream& operator>>(std::istream& is, Figure& fig) {
    fig.read(is);
    return is;
}


#endif