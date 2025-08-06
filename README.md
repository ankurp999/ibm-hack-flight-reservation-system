# Airline Reservation System with Dynamic Pricing

A comprehensive console-based airline reservation system implemented in C++ that supports booking, modifying, and cancelling flight tickets with dynamic pricing based on demand and booking timing.

## 🚀 Features

### Core Functionalities
- **Flight Booking**: Real-time seat availability checking with dynamic pricing
- **Ticket Modification**: Change flights, passenger details, meals, and baggage
- **Ticket Cancellation**: Cancel bookings with refund calculation
- **User Management**: Multiple user tiers (Regular, Silver, Gold) with discounts
- **Real-time Reporting**: Popular routes, busiest flights, and revenue analysis

### Advanced Features
- **Dynamic Pricing Algorithm**: Price varies based on:
  - Seat availability (demand surge up to 200%)
  - Days to departure (time-based pricing)
  - User tier discounts (up to 15% for Gold members)
- **Thread Safety**: Multi-user concurrent booking simulation
- **File Persistence**: Data storage and retrieval from text files
- **Custom Data Structures**: Priority queue implementation without STL
- **Add-on Services**: Meal selection and baggage weight pricing

## 🛠 Technical Implementation

### Classes and Design Patterns
```cpp
// Core Classes
class User            // User management and tier system
class Flight          // Flight data with thread-safe seat booking
class Booking         // Booking information with priority
class AirlineReservationSystem  // Main system controller

// Data Structures
template<typename T>
class PriorityQueue   // Custom max-heap implementation
```

### Thread Safety
- Mutex locks on flight seat operations
- System-wide mutex for critical operations
- Multi-threaded booking simulation

### Dynamic Pricing Formula
```cpp
finalPrice = basePrice × (1 + (demandSurge + timeSurge) / 100)
demandSurge = occupancyRate × 200%  // Up to 200% based on seats filled
timeSurge = timeBasedMultiplier     // Higher closer to departure
```

## 📋 Requirements

- **C++ Compiler**: Supporting C++17 standard
- **Threading Support**: pthread library
- **OS Compatibility**: Cross-platform (tested on macOS/Linux/Windows)

## 🚀 Getting Started

### Compilation
```bash
# Using the provided Makefile
make all          # Compile the program
make run          # Compile and run
make clean        # Clean compiled files
make help         # Show available commands

# Manual compilation
g++ -std=c++17 -Wall -Wextra -O2 -pthread -o airline_system airline_reservation_system.cpp
```

### Running the System
```bash
./airline_system
```

## 🎮 Usage Guide

### Menu Options
```
1. Book a Ticket                 - Create new flight reservations
2. Modify a Ticket              - Change existing booking details
3. Cancel a Ticket              - Cancel booking with refund
4. View Available Flights       - Display all flight information
5. View My Bookings            - Show user's active bookings
6. Generate Reports            - System analytics and statistics
7. Multi-User Booking Simulation - Thread safety demonstration
8. Register New User           - Add new users to system
9. Save Data                   - Persist data to files
0. Exit                        - Save and exit system
```

### Sample User Accounts
```
User ID: user1 - John Doe (Gold tier, 12000 points)
User ID: user2 - Jane Smith (Silver tier, 7500 points)  
User ID: user3 - Bob Johnson (Regular tier, 2000 points)
```

### Sample Flights
```
AA101: New York → Los Angeles (180 seats, $450 base)
AA102: Los Angeles → New York (180 seats, $450 base)
UA201: Chicago → Miami (150 seats, $320 base)
UA202: Miami → Chicago (150 seats, $320 base)
DL301: Atlanta → Seattle (200 seats, $380 base)
```

## 💡 Example Usage

### Booking a Ticket
```
Enter User ID: user1
Enter Flight ID: AA101
Enter Passenger Name: John Doe
Select Meal (0=None, 1=Vegetarian, 2=Non-Vegetarian, 3=Vegan): 1
Enter Baggage Weight (kg): 25

OUTPUT:
SUCCESS: Booking confirmed!
Booking ID: BK1001
Flight: AA101 (New York → Los Angeles)
Passenger: John Doe
Base Price: $523.50
Meal Fee: $15
Baggage Fee: $50
Tier Discount: 15%
Total Price: $588.50
Days to Departure: 14
```

## 🧪 Testing Features

### Dynamic Pricing Test
1. Book multiple tickets on the same flight
2. Observe price increases as seats fill up
3. Compare prices for different user tiers

### Thread Safety Test
```
Choose option 7 - Multi-User Booking Simulation
- 5 concurrent threads attempt to book the same flight
- Demonstrates proper mutex locking
- Shows real-time seat availability updates
```

### Persistence Test
1. Book several flights
2. Save data (option 9)
3. Restart program
4. Verify data loads correctly

## 📊 System Architecture

### File Structure
```
airline_reservation_system.cpp  - Main source code
Makefile                        - Build configuration  
README.md                      - Documentation
demo_script.txt               - Usage demonstration
flights.txt                   - Flight data storage
bookings.txt                  - Booking data storage
users.txt                     - User data storage
```

### Data Flow
```
User Input → System Validation → Dynamic Price Calculation → 
Thread-Safe Booking → Data Persistence → Confirmation Output
```

## 🔒 Concurrency & Thread Safety

### Synchronization Mechanisms
- **Flight Mutex**: Protects seat booking operations
- **System Mutex**: Guards critical system operations
- **Lock Guards**: RAII-style automatic lock management

### Multi-User Simulation
```cpp
// Demonstrates thread-safe concurrent bookings
for (int i = 1; i <= 5; i++) {
    threads.emplace_back([this, i, targetFlightId]() {
        // Concurrent booking attempts with proper synchronization
    });
}
```

## 📈 Performance Considerations

- **Time Complexity**: O(log n) for priority queue operations
- **Space Complexity**: O(n) for flight and booking storage
- **Thread Overhead**: Minimal mutex contention with fine-grained locking
- **Memory Management**: Automatic cleanup with RAII principles

## 🎯 Key Learning Outcomes

### Object-Oriented Programming
- **Encapsulation**: Private data members with controlled access
- **Inheritance**: User tier hierarchy system
- **Polymorphism**: Virtual function usage for extensibility

### Data Structures & Algorithms
- **Custom Priority Queue**: Max-heap implementation from scratch
- **Dynamic Pricing Algorithm**: Complex business logic implementation
- **Hash Maps**: Efficient data retrieval with std::map

### Systems Programming
- **Multi-threading**: Concurrent execution with proper synchronization
- **File I/O**: Persistent data storage and retrieval
- **Memory Management**: Safe resource handling

## 🔧 Customization & Extension

### Adding New Features
1. **New User Tiers**: Extend UserTier enum
2. **Additional Services**: Expand MealType and add-on services
3. **Complex Pricing**: Modify dynamic pricing algorithm
4. **Database Integration**: Replace file storage with database

### Configuration Options
```cpp
// Pricing parameters (easily configurable)
const double MAX_DEMAND_SURGE = 200.0;  // Maximum demand-based price increase
const double GOLD_TIER_DISCOUNT = 0.15; // Gold member discount
const int BASE_BAGGAGE_LIMIT = 20;      // Free baggage allowance
```

## 🐛 Error Handling

### Validation Checks
- Flight existence verification
- User authentication
- Seat availability confirmation
- Input sanitization

### Exception Safety
```cpp
try {
    AirlineReservationSystem system;
    system.run();
} catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
}
```

## 📝 Future Enhancements

- [ ] Web-based GUI interface
- [ ] Real-time flight tracking integration
- [ ] Payment gateway integration
- [ ] Email notification system
- [ ] Mobile app development
- [ ] Machine learning for demand prediction
- [ ] Multi-currency support
- [ ] Internationalization (i18n)

## 🤝 Contributing

Feel free to contribute to this project by:
1. Reporting bugs and issues
2. Suggesting new features
3. Improving code efficiency
4. Enhancing documentation

## 📄 License

This project is created for educational purposes and demonstrates advanced C++ programming concepts including OOP, multi-threading, and system design.

---

**Author**: Developed as a comprehensive airline reservation system showcasing professional C++ development practices.
