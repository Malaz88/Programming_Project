#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <algorithm> // max
#include <sstream>
#include "matrix_ops.h"
#include <stdexcept> // not necessary but makes sure all compilers will be ale to compile the code
#include <cctype> // provides character classification eg isdigit , isspace
using namespace std;

class Complex{
    private:
        float real;
        float imaginary;
    public:
    Complex() : real(0), imaginary(0) {}
    Complex(float x, float y) : real(x), imaginary(y) {}
    void setValue(float r, float i){
        real = r;
        imaginary = i;
    }
    float getReal() const{
        return real;
    }
    float getImaginary() const{
        return imaginary;
    }
    Complex operator+(const Complex& z) const {
        Complex zz;
        zz.real = real + z.real;
        zz.imaginary = imaginary + z.imaginary;
        return zz;
    }
    Complex operator-(const Complex& z) const{
        Complex zz;
        zz.real = real - z.real;
        zz.imaginary = imaginary - z.imaginary;
        return zz;
    }
    Complex operator*(const Complex& z) const{
        float a = (real * z.real) - (imaginary * z.imaginary);
        float b = (real * z.imaginary) + (imaginary * z.real);
        return Complex(a, b);
    }
    Complex operator/(const Complex& z) const {
        float denominator = (z.real * z.real) + (z.imaginary * z.imaginary);
        if (denominator == 0){
            throw std::runtime_error("ERROR");
        }
        float a = ((real * z.real) + (imaginary * z.imaginary)) / denominator;
        float b = ((imaginary * z.real) - (real * z.imaginary)) / denominator;
        return Complex(a, b);
    }
};

ostream& operator<<(ostream& out, const Complex& z){
    float realPart = z.getReal();
    float imaginaryPart = z.getImaginary();
    if(std::abs(realPart) < 1e-6){
        realPart = 0;
    }
    if(std::abs(imaginaryPart) < 1e-6){
        imaginaryPart = 0;
    }
    if(imaginaryPart == 0){
        return out << realPart;
    }
    if(realPart == 0){
        if(imaginaryPart > 0){
            return out << "i" << imaginaryPart;}
        else{
            return out << "-i" << std::abs(imaginaryPart);
        }
    }
    if(imaginaryPart > 0){
        return out << realPart << "+i" << imaginaryPart;
    }
    else{
        return out << realPart << "-i" << std::abs(imaginaryPart);
    }}

int main() {
    //tesing the constructor, getter function, setter function
    Complex z1;
    Complex z2(3.0f, 4.0f);
    //Should print the default constructor:
    cout << "Default: " << z1 << " (real=" << z1.getReal() << ", imag=" << z1.getImaginary() << ")\n";
    //should print the parameter construtor:
    cout << "Param:   " << z2 << "\n";
    //tests setter function; should print the updated value
    z1.setValue(1.0f, -2.0f);
    cout << "Updated: " << z1 << "\n\n";

    // testing operators:
    cout << "z2 + z1 = " << (z2 + z1) << "\n"; // should print 4+i2
    cout << "z2 - z1 = " << (z2 - z1) << "\n"; // should print 2+i6
    cout << "z2 * z1 = " << (z2 * z1) << "\n"; // should print 11-i2
    cout << "z2 / z1 = " << (z2 / z1) << "\n\n"; // should print -1+i2

    // edge cases:
    //zero real, zero imaginary
    cout << "Zero:      " << Complex(0.0f, 0.0f) << "\n";     // should print 0
    //real only:
    cout << "Pure real: " << Complex(-5.0f, 0.0f) << "\n";    // should print -5
    //positive imaginary only:
    cout << "Pos imag:  " << Complex(0.0f, 3.0f) << "\n";     // should print i3
    //negative imaginary only:
    cout << "Neg imag:  " << Complex(0.0f, -3.0f) << "\n";    // should print -i3
    //very tiny value that should round to zero:
    cout << "Clamped:   " << Complex(-1e-7f, -1e-7f) << "\n\n"; // should print 0

    //division by zero
    try {
        cout << (z2 / Complex(0.0f, 0.0f)) << "\n";
    } catch (const std::runtime_error& e) {
        cout << "Div by zero caught: " << e.what() << "\n"; // should print ERROR
    }

    return 0;
}
