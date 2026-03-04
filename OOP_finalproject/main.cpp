#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <sstream>
#include <iomanip>
#include <limits>
#include <array>

using namespace std;

// Defines M_PI if it's not already defined in cmath.
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Represents a point in a 2D space and provides operations like distance, translation, and scaling.
class Coordinates {
private:
    int x;
    int y;

public:
    // Initializes Coordinates with given x and y values.
    Coordinates(int x_val = 0, int y_val = 0) : x(x_val), y(y_val) {}

    // Returns the x-coordinate.
    int getX() const {
        return x;
    }

    // Returns the y-coordinate.
    int getY() const {
        return y;
    }

    // Sets the x-coordinate.
    void setX(int x_val) {
        x = x_val;
    }

    // Sets the y-coordinate.
    void setY(int y_val) {
        y = y_val;
    }

    // Calculates the Euclidean distance to another point.
    double distance(const Coordinates& p) const {
        int dx = p.x - x;
        int dy = p.y - y;
        return sqrt(static_cast<double>(dx * dx + dy * dy));
    }

    // Translates the point by given dx and dy amounts.
    void translate(int dx, int dy) {
        x += dx;
        y += dy;
    }

    // Scales the point's coordinates by a factor (multiplies or divides).
    void scale(int factor, bool sign) {
        if (sign) {
            x *= factor;
            y *= factor;
        } else {
            if (factor != 0) {
                x /= factor;
                y /= factor;
            } else {
                cerr << "Warning: Attempted to divide by zero during coordinate scaling.\n";
            }
        }
    }

    // Returns a string representation of the coordinates.
    string display() const {
        stringstream ss;
        ss << "X=" << x << " Y=" << y;
        return ss.str();
    }
};

// Abstract base class for all geometric shapes, defining common attributes and pure virtual functions.
class Shape {
protected:
    Coordinates position;
    int sides;            

public:
    // Initializes a Shape with number of sides and a position.
    Shape(int noOfSides, Coordinates coord) : sides(noOfSides), position(coord) {}

    // Returns the shape's position.
    Coordinates getCoordinates() const {
        return position;
    }

    // Returns the number of sides of the shape.
    int getSides() const {
        return sides;
    }

    // Sets the shape's position.
    void setCoordinates(Coordinates newCoord) {
        position = newCoord;
    }

    // Translates the shape's position.
    virtual void translate(int dx, int dy) {
        position.translate(dx, dy);
    }

    // Pure virtual function to scale the shape's dimensions.
    virtual void scale(int factor, bool sign) = 0;

    // Pure virtual function to calculate the shape's area.
    virtual double getArea() = 0;

    // Pure virtual function to calculate the shape's perimeter.
    virtual double getPerimeter() = 0;

    // Pure virtual function to return a string displaying shape details.
    virtual string display() = 0;

    // Virtual destructor to ensure proper cleanup of derived objects.
    virtual ~Shape() = default;
};

// Represents a rectangle, inheriting from Shape, with specific width and length.
class Rectangle : public Shape {
private:
    double width;
    double length;

public:
    // Initializes a Rectangle with position, width, and length.
    Rectangle(Coordinates pos, double w, double l)
        : Shape(4, pos), width(w), length(l) {}

    // Returns the width of the rectangle.
    double getWidth() const {
        return width;
    }

    // Returns the length of the rectangle.
    double getLength() const {
        return length;
    }

    // Sets the width of the rectangle.
    void setWidth(double w) {
        width = w;
    }

    // Sets the length of the rectangle.
    void setLength(double l) {
        length = l;
    }

    // Calculates and returns the area of the rectangle.
    double getArea() override {
        return width * length;
    }

    // Calculates and returns the perimeter of the rectangle.
    double getPerimeter() override {
        return 2 * (width + length);
    }

    // Scales the width and length of the rectangle.
    void scale(int factor, bool sign) override {
        if (sign) {
            width *= factor;
            length *= factor;
        } else {
            if (factor != 0) {
                width /= factor;
                length /= factor;
            } else {
                cerr << "Warning: Attempted to divide rectangle dimensions by zero.\n";
            }
        }
    }

    // Returns a formatted string with rectangle's details, area, and perimeter.
    string display() override {
        stringstream ss;
        ss << fixed << setprecision(2);
        ss << "Shape Type: Rectangle\n"
           << "Position (Top-Left): " << position.display() << "\n"
           << "Width: " << width << ", Length: " << length << "\n"
           << "Area: " << getArea() << ", Perimeter: " << getPerimeter();
        return ss.str();
    }
};

// Represents a square, inheriting from Shape, with a specific side length.
class Square : public Shape {
private:
    double side;

public:
    // Initializes a Square with position and side length.
    Square(Coordinates pos, double s)
        : Shape(4, pos), side(s) {}

    // Returns the side length of the square.
    double getSide() const {
        return side;
    }

    // Sets the side length of the square.
    void setSide(double s) {
        side = s;
    }

    // Calculates and returns the area of the square.
    double getArea() override {
        return side * side;
    }

    // Calculates and returns the perimeter of the square.
    double getPerimeter() override {
        return 4 * side;
    }

    // Scales the side length of the square.
    void scale(int factor, bool sign) override {
        if (sign) {
            side *= factor;
        } else {
            if (factor != 0) {
                side /= factor;
            } else {
                cerr << "Warning: Attempted to divide square side by zero.\n";
            }
        }
    }

    // Returns a formatted string with square's details, area, and perimeter.
    string display() override {
        stringstream ss;
        ss << fixed << setprecision(2);
        ss << "Shape Type: Square\n"
           << "Position (Top-Left): " << position.display() << "\n"
           << "Side: " << side << "\n"
           << "Area: " << getArea() << ", Perimeter: " << getPerimeter();
        return ss.str();
    }
};

// Represents a circle, inheriting from Shape, with a specific radius.
class Circle : public Shape {
private:
    double radius;

public:
    // Initializes a Circle with center position and radius.
    Circle(Coordinates center, double r)
        : Shape(0, center), radius(r) {}

    // Returns the radius of the circle.
    double getRadius() const {
        return radius;
    }

    // Sets the radius of the circle.
    void setRadius(double r) {
        radius = r;
    }

    // Calculates and returns the area of the circle.
    double getArea() override {
        return M_PI * radius * radius;
    }

    // Calculates and returns the circumference (perimeter) of the circle.
    double getPerimeter() override {
        return 2 * M_PI * radius;
    }

    // Scales the radius of the circle.
    void scale(int factor, bool sign) override {
        if (sign) {
            radius *= factor;
        } else {
            if (factor != 0) {
                radius /= factor;
            } else {
                cerr << "Warning: Attempted to divide circle radius by zero.\n";
            }
        }
    }

    // Returns a formatted string with circle's details, area, and perimeter.
    string display() override {
        stringstream ss;
        ss << fixed << setprecision(2);
        ss << "Shape Type: Circle\n"
           << "Center Position: " << position.display() << "\n"
           << "Radius: " << radius << "\n"
           << "Area: " << getArea() << ", Perimeter: " << getPerimeter();
        return ss.str();
    }
};

// Represents a triangle, inheriting from Shape, defined by three vertices.
class Triangle : public Shape {
private:
    array<Coordinates, 3> vertices;

    // Helper method to calculate the lengths of the triangle's three sides.
    array<double, 3> getSideLengths() const {
        double a = vertices[1].distance(vertices[2]);
        double b = vertices[0].distance(vertices[2]);
        double c = vertices[0].distance(vertices[1]);
        return {a, b, c};
    }

public:
    // Initializes a Triangle with its three vertices.
    Triangle(Coordinates v1, Coordinates v2, Coordinates v3)
        : Shape(3, v1) {
        vertices[0] = v1;
        vertices[1] = v2;
        vertices[2] = v3;
    }

    // Returns a specific vertex of the triangle by index.
    Coordinates getVertex(int index) const {
        if (index >= 0 && index < 3) {
            return vertices[index];
        }
        cerr << "Error: Invalid vertex index.\n";
        return Coordinates(0, 0);
    }

    // Sets a new Coordinate for a specific vertex.
    void setVertex(int index, Coordinates newVertex) {
        if (index >= 0 && index < 3) {
            vertices[index] = newVertex;
            if (index == 0) {
                position = newVertex;
            }
        } else {
            cerr << "Error: Invalid vertex index to set.\n";
        }
    }

    // Translates all three vertices of the triangle.
    void translate(int dx, int dy) override {
        for (int i = 0; i < 3; ++i) {
            vertices[i].translate(dx, dy);
        }
        position.translate(dx, dy);
    }

    // Scales all three vertices of the triangle.
    void scale(int factor, bool sign) override {
        for (int i = 0; i < 3; ++i) {
            vertices[i].scale(factor, sign);
        }
        position.scale(factor, sign);
    }

    // Calculates and returns the area of the triangle using Heron's formula.
    double getArea() override {
        array<double, 3> sides = getSideLengths();
        double a = sides[0];
        double b = sides[1];
        double c = sides[2];

        double s = (a + b + c) / 2.0;

        if (s < a || s < b || s < c) {
            return 0.0;
        }
        return sqrt(s * (s - a) * (s - b) * (s - c));
    }

    // Calculates and returns the perimeter of the triangle.
    double getPerimeter() override {
        array<double, 3> sides = getSideLengths();
        return sides[0] + sides[1] + sides[2];
    }

    // Returns a formatted string with triangle's details, including vertices, area, and perimeter.
    string display() override {
        stringstream ss;
        ss << fixed << setprecision(2);
        ss << "Shape Type: Triangle\n"
           << "Vertex 1: " << vertices[0].display() << "\n"
           << "Vertex 2: " << vertices[1].display() << "\n"
           << "Vertex 3: " << vertices[2].display() << "\n"
           << "Area: " << getArea() << ", Perimeter: " << getPerimeter();
        return ss.str();
    }
};

// Manages a collection of Shape objects, providing operations to add, remove, display, translate, and scale them.
class ShapeList {
private:
    vector<Shape*> shapes;

public:
    // Initializes an empty ShapeList.
    ShapeList() {}

    // Cleans up dynamically allocated Shape objects to prevent memory leaks.
    ~ShapeList() {
        for (Shape* s : shapes) {
            delete s;
        }
        shapes.clear();
    }

    // Adds a new Shape object to the list.
    void addShape(Shape* s) {
        if (s != nullptr) {
            shapes.push_back(s);
            cout << "Shape added to list.\n";
        } else {
            cerr << "Error: Attempted to add a null shape pointer to the list.\n";
        }
    }

    // Removes a shape from the list at a specific position, deallocating its memory.
    bool deleteShape(int pos) {
        if (pos >= 0 && pos < shapes.size()) {
            delete shapes[pos];
            shapes.erase(shapes.begin() + pos);
            return true;
        }
        cerr << "Error: Invalid position (" << pos << ") for deleting shape. List size: " << shapes.size() << ".\n";
        return false;
    }

    // Returns a pointer to the Shape object at a specific position.
    Shape* getShape(int pos) const {
        if (pos >= 0 && pos < shapes.size()) {
            return shapes[pos];
        }
        return nullptr;
    }

    // Translates all shapes in the list by given dx and dy amounts.
    void translateShapes(int dx, int dy) {
        if (shapes.empty()) {
            cout << "No shapes to translate.\n";
            return;
        }
        for (Shape* s : shapes) {
            s->translate(dx, dy);
        }
        cout << "All shapes translated by (dx: " << dx << ", dy: " << dy << ").\n";
    }

    // Scales all shapes in the list by a given factor.
    void scaleShapes(int factor, bool sign) {
        if (shapes.empty()) {
            cout << "No shapes to scale.\n";
            return;
        }
        if (factor == 0 && !sign) {
            cerr << "Error: Cannot scale down by factor 0.\n";
            return;
        }
        for (Shape* s : shapes) {
            s->scale(factor, sign);
        }
        cout << "All shapes scaled by factor " << factor << " (" << (sign ? "multiplying" : "dividing") << ").\n";
    }

    // Returns the current number of shapes in the list.
    int getNumberOfShapes() const {
        return static_cast<int>(shapes.size());
    }

    // Returns a formatted string containing details of all shapes in the list.
    string displayAllShapes() const {
        stringstream ss;
        if (shapes.empty()) {
            ss << "No shapes in the list to display.\n";
        } else {
            ss << "--- All Shapes in List (" << getNumberOfShapes() << ") ---\n";
            for (int i = 0; i < shapes.size(); ++i) {
                ss << "--- Shape " << (i) << " (0-indexed) ---\n";
                ss << shapes[i]->display() << "\n";
                if (i < shapes.size() - 1) {
                    ss << "---------------------------\n";
                }
            }
            ss << "---------------------------\n";
        }
        return ss.str();
    }

    // Returns the area of the shape at the specified position.
    double getAreaAtPosition(int pos) const {
        Shape* s = getShape(pos);
        if (s != nullptr) {
            return s->getArea();
        }
        cerr << "Error: Cannot calculate area. Invalid position or no shape found at " << pos << ".\n";
        return 0.0;
    }

    // Returns the perimeter of the shape at the specified position.
    double getPerimeterAtPosition(int pos) const {
        Shape* s = getShape(pos);
        if (s != nullptr) {
            return s->getPerimeter();
        }
        cerr << "Error: Cannot calculate perimeter. Invalid position or no shape found at " << pos << ".\n";
        return 0.0;
    }
};

// Displays the main menu options to the console.
void displayMenu() {
    cout << "\n--- Shape Management System Menu ---\n";
    cout << "1. Add a new shape\n";
    cout << "2. Remove a shape by position\n";
    cout << "3. Get information about a shape by position\n";
    cout << "4. Calculate area and perimeter of a shape by position\n";
    cout << "5. Display information of all shapes\n";
    cout << "6. Translate all shapes\n";
    cout << "7. Scale all shapes\n";
    cout << "8. Run unit tests\n";
    cout << "0. Quit program\n";
    cout << "Enter your choice: ";
}

// Prompts the user for an integer input and handles invalid input.
int getIntInput() {
    int choice;
    while (!(cin >> choice)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// Prompts the user for a double input and handles invalid input.
double getDoubleInput() {
    double value;
    while (!(cin >> value)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// Unit test function to verify shape operations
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

    // Let's check we've got 5 shapes in total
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

    // Let's print out all the shapes we've added
    cout << "--- Display All Shapes ---\n";
    cout << sl.displayAllShapes();
    passes++; // If it shows without crashing, we'll call it a pass

    // Try deleting the third shape (that's the circle we added)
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

    // Let's double the size of all shapes
    sl.scaleShapes(2, true);
    double newArea = sl.getAreaAtPosition(0); // triangle again
    if (newArea > 0) {
        cout << "pass - scaling successful\n"; passes++;
    } else {
        cout << "fail - scaling incorrect (" << newArea << ")\n"; fails++;
    }

    // Let's show everything again after moving and scaling
    cout << "--- Display After Translate + Scale ---\n";
    cout << sl.displayAllShapes();
    passes++;

    // Try deleting a shape that doesn't exist, like at position 20
    if (!sl.deleteShape(20)) {
        cout << "pass - invalid delete handled\n"; passes++;
    } else {
        cout << "fail - invalid delete passed\n"; fails++;
    }

    // Try asking for area of a shape in a position that's too far (like 100)
    double invalidArea = sl.getAreaAtPosition(100);
    if (invalidArea == 0.0) {
        cout << "pass - invalid area handled\n"; passes++;
    } else {
        cout << "fail - invalid area returned " << invalidArea << "\n"; fails++;
    }

    // All done! Let's see how we did
    cout << "\n--- UNIT TEST COMPLETE ---\n";
    cout << "Passed: " << passes << ", Failed: " << fails << "\n";
}

// Main function: Entry point of the console application, managing user interaction and shape operations.
int main() {
    ShapeList shapeList;
    int choice;

    do {
        displayMenu();
        choice = getIntInput();

        switch (choice) {
            case 1: {
                cout << "\n--- Add New Shape ---\n";
                cout << "1. Square\n";
                cout << "2. Rectangle\n";
                cout << "3. Circle\n";
                cout << "4. Triangle\n";
                cout << "Enter shape type: ";
                int shapeTypeChoice = getIntInput();

                int x, y;
                cout << "Enter X coordinate for position (Top-Left/Center/Vertex): ";
                x = getIntInput();
                cout << "Enter Y coordinate for position (Top-Left/Center/Vertex): ";
                y = getIntInput();
                Coordinates pos(x, y);

                Shape* newShape = nullptr;
                switch (shapeTypeChoice) {
                    case 1: {
                        double side;
                        cout << "Enter side length: ";
                        side = getDoubleInput();
                        newShape = new Square(pos, side);
                        break;
                    }
                    case 2: {
                        double width, length;
                        cout << "Enter width: ";
                        width = getDoubleInput();
                        cout << "Enter length: ";
                        length = getDoubleInput();
                        newShape = new Rectangle(pos, width, length);
                        break;
                    }
                    case 3: {
                        double radius;
                        cout << "Enter radius: ";
                        radius = getDoubleInput();
                        newShape = new Circle(pos, radius);
                        break;
                    }
                    case 4: {
                        int x2, y2, x3, y3;
                        cout << "Enter X coordinate for Vertex 2: ";
                        x2 = getIntInput();
                        cout << "Enter Y coordinate for Vertex 2: ";
                        y2 = getIntInput();
                        Coordinates v2(x2, y2);

                        cout << "Enter X coordinate for Vertex 3: ";
                        x3 = getIntInput();
                        cout << "Enter Y coordinate for Vertex 3: ";
                        y3 = getIntInput();
                        Coordinates v3(x3, y3);

                        newShape = new Triangle(pos, v2, v3);
                        break;
                    }
                    default:
                        cout << "Invalid shape type choice.\n";
                        break;
                }
                if (newShape) {
                    shapeList.addShape(newShape);
                } else {
                    cerr << "Failed to create shape.\n";
                }
                break;
            }
            case 2: {
                cout << "\n--- Remove Shape ---\n";
                if (shapeList.getNumberOfShapes() == 0) {
                    cout << "No shapes to remove.\n";
                    break;
                }
                cout << "Enter position of shape to remove (0-indexed, 0 to " << shapeList.getNumberOfShapes() - 1 << "): ";
                int pos = getIntInput();
                if (shapeList.deleteShape(pos)) {
                    cout << "Shape at position " << pos << " removed.\n";
                } else {
                    cout << "No shape found at position " << pos << ". Please check the position.\n";
                }
                break;
            }
            case 3: {
                cout << "\n--- Shape Information ---\n";
                if (shapeList.getNumberOfShapes() == 0) {
                    cout << "No shapes to display information for.\n";
                    break;
                }
                cout << "Enter position of shape to get info (0-indexed, 0 to " << shapeList.getNumberOfShapes() - 1 << "): ";
                int pos = getIntInput();
                Shape* s = shapeList.getShape(pos);
                if (s != nullptr) {
                    cout << "--- Shape " << pos << " (0-indexed) ---\n";
                    cout << s->display() << "\n";
                } else {
                    cout << "No shape found at position " << pos << ". Please check the position.\n";
                }
                break;
            }
            case 4: {
                cout << "\n--- Area and Perimeter ---\n";
                if (shapeList.getNumberOfShapes() == 0) {
                    cout << "No shapes to calculate area/perimeter for.\n";
                    break;
                }
                cout << "Enter position of shape (0-indexed, 0 to " << shapeList.getNumberOfShapes() - 1 << "): ";
                int pos = getIntInput();
                Shape* s = shapeList.getShape(pos);
                if (s != nullptr) {
                    cout << fixed << setprecision(2);
                    cout << "Area: " << s->getArea() << ", Perimeter: " << s->getPerimeter() << "\n";
                } else {
                    cout << "No shape found at position " << pos << ". Cannot calculate area/perimeter.\n";
                }
                break;
            }
            case 5: {
                cout << shapeList.displayAllShapes();
                break;
            }
            case 6: {
                cout << "\n--- Translate All Shapes ---\n";
                if (shapeList.getNumberOfShapes() == 0) {
                    cout << "No shapes to translate.\n";
                    break;
                }
                int dx, dy;
                cout << "Enter amount to translate in X direction (dx): ";
                dx = getIntInput();
                cout << "Enter amount to translate in Y direction (dy): ";
                dy = getIntInput();
                shapeList.translateShapes(dx, dy);
                break;
            }
            case 7: {
                cout << "\n--- Scale All Shapes ---\n";
                if (shapeList.getNumberOfShapes() == 0) {
                    cout << "No shapes to scale.\n";
                    break;
                }
                int factor;
                cout << "Enter scale factor (integer): ";
                factor = getIntInput();
                cout << "Scale by (1 for multiply, 0 for divide): ";
                bool sign = (getIntInput() == 1);
                shapeList.scaleShapes(factor, sign);
                break;
            }
            case 8: {
                cout << "\n--- Running Unit Tests ---\n";
                UnitTest();
                break;
            }
            case 0: {
                cout << "Exiting Shape Management System. Goodbye!\n";
                break;
            }
            default: {
                cout << "Invalid choice. Please try again.\n";
                break;
            }
        }
    } while (choice != 0);

    return 0;
}