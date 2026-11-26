#include <iostream>
#include <cmath>
#include <iomanip>

const double EPS = 0.000000001;

const double MIN_X = -12.0;
const double MAX_X = 12.0;
const double MIN_Y = -10.0;
const double MAX_Y = 10.0;

const double LEFT_C_X = -6.0;
const double LEFT_C_Y = 0.0;

const double RIGHT_C_X = 6.0;
const double RIGHT_C_Y = 0.0;

const double C_RADIUS = 2.5;

const int OUTSIDE = 0;
const int UNDEFINED = 1;
const int WHITE = 2;
const int BLACK = 3;

const int MaxPoints = 2500;



int whereIsPoint (double x, double y){

if(x<MIN_X-EPS||x>MAX_X+EPS||y<MIN_Y-EPS||y>MAX_Y+EPS){
    return OUTSIDE;
}

if(std::abs(x-MIN_X)<=EPS||std::abs(x-MAX_X)<=EPS||std::abs(y-MIN_Y)<=EPS||std::abs(y-MAX_Y)<=EPS){
    return UNDEFINED;
}

double innerR = (C_RADIUS - EPS) * (C_RADIUS - EPS);
double outerR = (C_RADIUS + EPS) * (C_RADIUS + EPS);

double distLeft = (x - LEFT_C_X) * (x - LEFT_C_X) + (y - LEFT_C_Y) * (y - LEFT_C_Y);

    if (distLeft < innerR) {
        return WHITE;
    }
    if (distLeft <= outerR) {
        return UNDEFINED;
    }

    double distRight = (x - RIGHT_C_X) * (x - RIGHT_C_X) + (y - RIGHT_C_Y) * (y - RIGHT_C_Y);

    if (distRight < innerR) {
        return BLACK;
    }
    if (distRight <= outerR) {
        return UNDEFINED;
    }

    if(std::abs(x)<=EPS||std::abs(y)<=EPS){
        return UNDEFINED;
    }

    if((x>0&&y>0)||(x<0&&y<0)){
        return BLACK;
    }else{
        return WHITE;
    }
}

void printMenu() {
    std::cout << "\n========== GEOMETRIC ANALYZER ==========" << std::endl;
    std::cout << "1. Analyze one point" << std::endl;
    std::cout << "2. Analyze a sequence of points" << std::endl;
    std::cout << "3. Analyze a coordinate grid" << std::endl;
    std::cout << "4. Show figure rules" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choose an option: ";
}

void FigureRules() {
    std::cout << "The outer rectangle's points are at: (" << MIN_X << ", " << MIN_Y << "), ("
              << MIN_X << ", " << MAX_Y << "), (" << MAX_X << ", " << MIN_Y << "), (" << MAX_X << ", " << MAX_Y << ")" << std::endl;
    std::cout << "Coordinate boundaries: X in [" << MIN_X << ", " << MAX_X << "], Y in [" << MIN_Y << ", " << MAX_Y << "]" << std::endl;
    std::cout << "The centers of the two inner circles are at: (" << LEFT_C_X << ", " << LEFT_C_Y << ") and (" << RIGHT_C_X << ", " << RIGHT_C_Y << ")" << std::endl;
    std::cout << "The radius of both circles is: " << C_RADIUS << std::endl;
    
    std::cout << "Coloring and classification rules:"<< std::endl;
    std::cout << " - White: inside the left circle, or inside quadrant II (x < 0, y > 0) and quadrant IV (x > 0, y < 0) outside the circles." << std::endl;
    std::cout << " - Black: inside the right circle, or inside quadrant I (x > 0, y > 0) and quadrant III (x < 0, y < 0) outside the circles." << std::endl;
    std::cout << " - Undefined: when the point is sitting on the rectangle's edges or the circle's contour's or the X-axis inside the rectangle and outside the circles or the Y-axis." << std::endl;
    std::cout << " - When the point is on the X-axis inside the rectangle and inside the circles it takes the color of the circle it is in." << std::endl;
    std::cout << " - Outside: outside the outer rectangle." << std::endl;
}

void PrintCategory(int category){
    switch(category){
        case OUTSIDE:
            std::cout<<"Outside"<<std::endl;
            break;
        case UNDEFINED:
            std::cout<<"Undefined"<<std::endl;
            break;
        case WHITE:
            std::cout<<"White"<<std::endl;
            break;
        case BLACK:
            std::cout<<"Black"<<std::endl;
            break;
    }
}

void AnalyzePoint() {
    double x, y;
    std::cout << "Enter (x, y): ";
    std::cin >> x >> y;
    int category = whereIsPoint(x, y);
    PrintCategory(category);
}
double zero(double val){
    if(std::abs(val)<=EPS){
        return 0.0;
    }
    return val;
}

void printStatistics(int whiteCount, int blackCount, int undefinedCount, int outsideCount, double sumX, double sumY, int n, double minX, double maxX, double minY, double maxY) {
    std::cout << "Statistics:" << std::endl;
    std::cout << "Total points analyzed: " << n << std::endl;
    std::cout << "White: " << whiteCount << std::endl;
    std::cout << "Black: " << blackCount << std::endl;
    std::cout << "Undefined: " << undefinedCount << std::endl;
    std::cout << "Outside: " << outsideCount << std::endl;

    if (n > 0) {
        std::cout<< "White percentage: " << (static_cast<double>(whiteCount) / n) * 100 << "%" << std::endl;
        std::cout<< "Black percentage: " << (static_cast<double>(blackCount) / n) * 100 << "%" << std::endl;
        std::cout<< "Undefined percentage: " << (static_cast<double>(undefinedCount) / n) * 100 << "%"  << std::endl;
        std::cout<< "Outside percentage: " << (static_cast<double>(outsideCount) / n) * 100 << "%"  << std::endl;
        std::cout << "Average X: " << zero(sumX / n) << std::endl;
        std::cout << "Average Y: " << zero(sumY / n) << std::endl;
        std::cout << "Minimum X: " << zero(minX) << std::endl;
        std::cout << "Maximum X: " << zero(maxX) << std::endl;
        std::cout << "Minimum Y: " << zero(minY) << std::endl;
        std::cout << "Maximum Y: " << zero(maxY) << std::endl;
    }
}

void AnalyzeSequence() {
    int n;
    std::cout << "Enter the number of points: ";
    std::cin >> n;
    while (n < 0) {
        std::cout << "Please enter a non-negative number of points: ";
        std::cin >> n;
    }
    int whiteCount = 0, blackCount = 0, undefinedCount = 0, outsideCount = 0;
    double sumX = 0.0, sumY = 0.0;
    double maxX=0.0, maxY=0.0, minX=0.0, minY=0.0;
    for (int i = 0; i < n; ++i) {
        double x, y;
        std::cout << "Enter point " << (i + 1) << " (x, y): ";
        std::cin >> x >> y;
        int category = whereIsPoint(x, y);
        std::cout << "(" << zero(x) << ", " << zero(y) << ") -> ";
        PrintCategory(category);

        if (category == WHITE) ++whiteCount;
        else if (category == BLACK) ++blackCount;
        else if (category == UNDEFINED) ++undefinedCount;
        else if (category == OUTSIDE) ++outsideCount;

        sumX += x;
        sumY += y;

        if (i == 0) {
            minX = maxX = x;
            minY = maxY = y;
        } else {
            if (x < minX) minX = x;
            if (x > maxX) maxX = x;
            if (y < minY) minY = y;
            if (y > maxY) maxY = y;
        }
    }
    printStatistics(whiteCount, blackCount, undefinedCount, outsideCount, sumX, sumY, n, minX, maxX, minY, maxY);
}

void analyzeGrid(){
double startX, endX, stepX;
double startY, endY, stepY;
std::cout<< "enter startX: ";
std::cin>>startX;
std::cout<< "enter endX: ";
std::cin>>endX;
while(endX<startX){
    std::cout<< "endX must be greater than startX. Please enter endX again: ";
    std::cin>>endX;
}
std::cout<< "enter stepX: ";
std::cin>>stepX;
while(stepX<=0){
    std::cout<< "stepX must be positive. Please enter stepX again: ";
    std::cin>>stepX;
}
std::cout<< "enter startY: ";
std::cin>>startY;
std::cout<< "enter endY: ";
std::cin>>endY;
while(endY<startY){
    std::cout<< "endY must be greater than startY. Please enter endY again: ";
    std::cin>>endY;
}
std::cout<< "enter stepY: ";
std::cin>>stepY;
while(stepY<=0){
    std::cout<< "stepY must be positive. Please enter stepY again: ";
    std::cin>>stepY;
}

int totalCount = 0;
int whiteCount = 0, blackCount = 0, undefinedCount = 0, outsideCount = 0;
double sumX = 0.0, sumY = 0.0;
double maxX=0.0, maxY=0.0, minX=0.0, minY=0.0;
bool reachedLimit = false;

for(double y=startY; y<=endY+EPS;y+=stepY){
    for(double x=startX;x<=endX+EPS;x+=stepX){
        if (totalCount==MaxPoints) {
            reachedLimit = true;
            break;
        }
        int category = whereIsPoint(x, y);
        std::cout << "(" << zero(x) << ", " << zero(y) << ") -> ";
        PrintCategory(category);
        if (category == WHITE) ++whiteCount;
            else if (category == BLACK) ++blackCount;
            else if (category == UNDEFINED) ++undefinedCount;
            else if (category == OUTSIDE) ++outsideCount;

            sumX += x;
            sumY += y;

            if (totalCount == 0) {
                minX = maxX = x;
                minY = maxY = y;
            } else {
                if (x < minX) minX = x;
                if (x > maxX) maxX = x;
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }

            ++totalCount;
        }
        if (reachedLimit){
            break;
        }
    }
    if (reachedLimit){
        std::cout<<"reached maximum points("<<MaxPoints<<"). Stopping analysis."<<std::endl;
    }
    printStatistics(whiteCount, blackCount, undefinedCount, outsideCount, sumX, sumY, totalCount, minX, maxX, minY, maxY);
}

int main()
{
std::cout<<std::setprecision(12);
FigureRules();
int option;
do {
    printMenu();
    std::cin >> option;
    switch (option){
        case 1:
            AnalyzePoint();
            break;
        case 2:
            AnalyzeSequence();
            break;
        case 3:
            analyzeGrid();
            break;
        case 4:
            FigureRules();
            break;
        case 0:
            std::cout << "Exiting the program." << std::endl;
            break;
        default:
            std::cout << "Invalid option." << std::endl;
            break;
    }
} while (option != 0);

    return 0;
}
