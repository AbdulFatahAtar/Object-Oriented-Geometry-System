# Object-Oriented Geometry System (C++)

## Project Overview

This project is a console-based C++ application that demonstrates the use of Object-Oriented Programming (OOP) principles to model and manipulate geometric shapes.

The program allows the creation and manipulation of shapes such as rectangles. It supports operations like calculating area and perimeter, translating shapes in a coordinate system, and scaling shapes.

The main goal of the project is to apply fundamental OOP concepts including:

- Encapsulation
- Inheritance
- Polymorphism
- Abstraction

## Features

The system supports the following functionality:

- Representing points using a coordinate system
- Creating geometric shapes
- Calculating area and perimeter
- Moving shapes in a 2D plane
- Scaling shapes up or down
- Displaying shape information

## Object-Oriented Design

The project is structured using several classes.

### Coordinates Class

Represents a point in a 2D coordinate system.

Functions include:

- Getting and setting X and Y values
- Calculating the distance between two points
- Translating a point
- Scaling coordinates

### Shape (Abstract Class)

The base class for all shapes.

Contains common attributes:

- Position (Coordinates)
- Number of sides

Defines pure virtual functions:

- getArea()
- getPerimeter()
- scale()
- display()

These functions must be implemented by derived classes.

### Rectangle Class

A derived class from the Shape base class.

Additional attributes:

- Width
- Length

Provides implementations for:

- Area calculation
- Perimeter calculation
- Shape scaling
- Shape display

## Technologies Used

- Language: C++
- Concepts: Object-Oriented Programming
- Compiler: Standard C++ compiler (e.g., g++)

## Learning Objectives

This project was developed as part of an academic assignment to demonstrate understanding of:

- Object-Oriented Programming in C++
- Class design
- Inheritance structures
- Abstract classes
- Virtual functions

## How to Run

1. Compile the program:
