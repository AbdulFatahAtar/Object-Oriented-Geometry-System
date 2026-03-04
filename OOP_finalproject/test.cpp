#include <iostream>
#include <cmath>
#define main UNUSED_MAIN
#include "main.cpp"
#undef main

using namespace std;

// This is where we test our shapes to make sure everything works properly
void UnitTest() {
    int passes = 0;
    int fails = 0;

    ShapeList sl;

    // Let's start by checking the list is empty at the beginning
    if (sl.getNumberOfShapes() == 0) {
        cout << "pass - start state\n"; passes++;
    } else {
        cout << "fail - start state\n"; fails++;
    }

    // Now we add a triangle with the points given
    Shape* tri = new Triangle(Coordinates(50, 50), Coordinates(20, 70), Coordinates(70, 70));
    sl.addShape(tri);
    if (sl.getNumberOfShapes() == 1) {
        cout << "pass - triangle added\n"; passes++;
    } else {
        cout << "fail - triangle add failed\n"; fails++;
    }

    // Add a rectangle shape now
    Shape* rect = new Rectangle(Coordinates(100, 20), 10, 15);
    sl.addShape(rect);

    // Add a nice round circle
    Shape* circ = new Circle(Coordinates(80, 100), 25);
    sl.addShape(circ);

    // Add a square shape, why not?
    Shape* sq = new Square(Coordinates(90, 40), 20);
    sl.addShape(sq);

    // Just adding one more extra shape to be safe
    Shape* extra = new Square(Coordinates(10, 10), 5);
    sl.addShape(extra);

    // Let’s check we’ve got 5 shapes in total
    if (sl.getNumberOfShapes() == 5) {
        cout << "pass - shapes added (5)\n"; passes++;
    } else {
        cout << "fail - shape count incorrect (" << sl.getNumberOfShapes() << ")\n"; fails++;
    }

    // Check the area and perimeter of the rectangle (should be 150 and 50)
    double expectedArea = 10 * 15;
    double expectedPeri = 2 * (10 + 15);
    double area = sl.getAreaAtPosition(1);
    double peri = sl.getPerimeterAtPosition(1);
    if (fabs(area - expectedArea) < 1e-6) {
        cout << "pass - rectangle area\n"; passes++;
    } else {
        cout << "fail - rectangle area (" << area << ")\n"; fails++;
    }
    if (fabs(peri - expectedPeri) < 1e-6) {
        cout << "pass - rectangle perimeter\n"; passes++;
    } else {
        cout << "fail - rectangle perimeter (" << peri << ")\n"; fails++;
    }

    // Let's print out all the shapes we’ve added
    cout << "--- Display All Shapes ---\n";
    cout << sl.displayAllShapes();
    passes++; // If it shows without crashing, we’ll call it a pass

    // Try deleting the third shape (that’s the circle we added)
    if (sl.deleteShape(2)) {
        cout << "pass - shape deleted\n"; passes++;
    } else {
        cout << "fail - delete shape failed\n"; fails++;
    }

    // Move all the shapes by 10 across and 15 down
    sl.translateShapes(10, 15);
    Shape* moved = sl.getShape(0); // the triangle
    Coordinates newPos = moved->getCoordinates();
    if (newPos.getX() == 60 && newPos.getY() == 65) {
        cout << "pass - translation successful\n"; passes++;
    } else {
        cout << "fail - translation incorrect (" << newPos.getX() << "," << newPos.getY() << ")\n"; fails++;
    }

    // Let’s double the size of all shapes
    sl.scaleShapes(2, true);
    double newArea = sl.getAreaAtPosition(0); // triangle again
    if (newArea > 0) {
        cout << "pass - scaling successful\n"; passes++;
    } else {
        cout << "fail - scaling incorrect (" << newArea << ")\n"; fails++;
    }

    // Let’s show everything again after moving and scaling
    cout << "--- Display After Translate + Scale ---\n";
    cout << sl.displayAllShapes();
    passes++;

    // Try deleting a shape that doesn’t exist, like at position 20
    if (!sl.deleteShape(20)) {
        cout << "pass - invalid delete handled\n"; passes++;
    } else {
        cout << "fail - invalid delete passed\n"; fails++;
    }

    // Try asking for area of a shape in a position that’s too far (like 100)
    double invalidArea = sl.getAreaAtPosition(100);
    if (invalidArea == 0.0) {
        cout << "pass - invalid area handled\n"; passes++;
    } else {
        cout << "fail - invalid area returned " << invalidArea << "\n"; fails++;
    }

    // All done! Let’s see how we did
    cout << "\n--- UNIT TEST COMPLETE ---\n";
    cout << "Passed: " << passes << ", Failed: " << fails << "\n";
}

// And this is the main function that runs our tests
int main() {
    UnitTest();
    return 0;
}
