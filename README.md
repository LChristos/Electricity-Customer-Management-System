# Electricity Customer Management System

This project was developed as part of a university course assignment. It implements a console-based C application for basic electricity provider customer system where it manages up to 20 users can register, log in, manage their informations, calculate monthly electricity charges, make payments, and view their most expensive paid month. All data is stored in memory.

## Features
- Register up to 20 customers
- Automatic username generation from the customer's surname
- Customer login with username and password
- View customer information
- Modify address information
- Calculate electricity costs for all 12 months
- Pay individual monthly bills
- Find the most expensive paid month
- Console-based menu navigation

## Cost Calculation Formula
The electricity cost is calculated using the following formula:

`Final Charge = Square Meters * kWh * Energy Rate * (Days in Month / 365)`
