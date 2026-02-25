/**
 * @file affine.cpp
 * @author Bob Lowe
 * @brief Perform affine transformations on 2D points.
 * @version 0.1
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "matrix.h"
#include <iostream>
#include <cmath>

using namespace std;

// Transformation Matrix Creation Functions

/**
 * @brief Create a 3x3 identity matrix.
 * 
 * @return Matrix 
 */
Matrix transIdent();

/**
 * @brief Rotate about an angle in degrees
 * 
 * @param angle 
 * @return Matrix 
 */
Matrix transRotate(double angle);


/**
 * @brief Scale by factors sx and sy
 * 
 * @param sx 
 * @param sy 
 * @return Matrix 
 */
Matrix transScale(double sx, double sy);

/**
 * @brief Translate by tx and ty
 * 
 * @param tx 
 * @param ty 
 * @return Matrix 
 */
Matrix translate(double tx, double ty);

/**
 * @brief Prompt the user for transformations, return the resultant matrix.
 * 
 * @return Matrix 
 */
Matrix transformMenu();

/**
 * @brief Get the 3 element column vector affine point from the user.
 * 
 * @return Matrix 
 */
Matrix getPoint();

int main() 
{
    Matrix transform = transformMenu();

    // Display the transformation matrix
    cout << "Transformation Matrix: " << endl;
    cout << transform << endl;
    cout << endl;

    // transform points
    while(cin) {
        Matrix point = getPoint();
        point = transform * point;
        if(cin) {
            cout << "Transformed Point: (" 
                 << point.at(0,0) << ", " << point.at(1,0) << ")" << endl;
        }
    }
}


// build an identity matrix
Matrix transIdent()
{
    Matrix ident{3,3};

    for(int i=0; i<3; i++) {
        for(int j=0; j<3; j++) {
            ident.at(i,j) = i==j ? 1 : 0;
        }
    }

    return ident;
}


// build a rotation matrix
Matrix transRotate(double angle)
{
    double angleRad = angle * M_PI / 180;
    Matrix rotation = transIdent();
    rotation.at(0,0) = cos(angleRad);
    rotation.at(0,1) = -sin(angleRad);
    rotation.at(1,0) = sin(angleRad);
    rotation.at(1,1) = cos(angleRad);

    return rotation;
}

// build a scaling matrix
Matrix transScale(double sx, double sy) 
{
    Matrix scaling=transIdent();
    scaling.at(0,0) = sx;
    scaling.at(1,1) = sy;

    return scaling;
}

// build a translation matrix
Matrix translate(double tx, double ty) 
{
    Matrix translation = transIdent();
    translation.at(0,2) = tx;
    translation.at(1,2) = ty;

    return translation;
}

// do the transformation menu
Matrix transformMenu()
{
    Matrix result = transIdent();
    double x,y,angle;
    char choice;

    do {
        // get the choice
        cout << "(T)ranslate, (R)otate, (S)cale, or (D)one? ";
        cin >> choice;
        choice = toupper(choice);

        // Do the choice
        switch(choice) {
            case 'T':
                cout << "Enter the x and y translation: ";
                cin >> x >> y;
                result = translate(x,y) * result;
                break;
            case 'R':
                cout << "Enter the angle of rotation (degrees): ";
                cin >> angle;
                result = transRotate(angle) * result;
                break;
            case 'S':
                cout << "Enter the x and y scaling factors: ";
                cin >> x >> y;
                result = transScale(x,y) * result;
                break;
            case 'D':
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }

    }while(choice != 'D');

    return result;
}


// get the point from the user 
Matrix getPoint() 
{
    Matrix point{3,1};
    cout << "Enter x and y: ";
    cin >> point.at(0,0) >> point.at(1,0);
    point.at(2,0) = 1.0;

    return point;
}