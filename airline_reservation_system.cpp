#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <sstream>
#include <thread>
#include <mutex>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <random>

// Custom Priority Queue implementation (since we're not using STL)
template<typename T>
class PriorityQueue {
private:
    std::vector<T> heap;
    
    void heapifyUp(int index) {
        if (index == 0) return;
        int parent = (index - 1) / 2;
        if (heap[parent] < heap[index]) {
            std::swap(heap[parent], heap[index]);
            heapifyUp(parent);
        }
    }
    
    void heapifyDown(int index) {
        int largest = index;
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        
        if (left < heap.size() && heap[left] > heap[largest])
            largest = left;
        if (right < heap.size() && heap[right] > heap[largest])
            largest = right;
            
        if (largest != index) {
            std::swap(heap[index], heap[largest]);
            heapifyDown(largest);
        }
    }
    
public:
    void push(const T& item) {
        heap.push_back(item);
        heapifyUp(heap.size() - 1);
    }
    
    T top() const {
        if (heap.empty()) throw std::runtime_error("Priority queue is empty");
        return heap[0];
    }
    
    void pop() {
        if (heap.empty()) throw std::runtime_error("Priority queue is empty");
        heap[0] = heap.back();
        heap.pop_back();
        if (!heap.empty()) heapifyDown(0);
    }
    
    bool empty() const { return heap.empty(); }
    size_t size() const { return heap.size(); }
};

// Forward declarations
class Flight;
class Booking;
class User;

// Enum for user tiers
enum class UserTier {
    REGULAR,
    SILVER,
    GOLD
};

// Meal selection enum
enum class MealType {
    NONE,
    VEGETARIAN,
    NON_VEGETARIAN,
    VEGAN
};

// User class
class User {
public:
    std::string userId;
    std::string name;
    std::string email;
    UserTier tier;
    int frequentFlyerPoints;
    
    User() : tier(UserTier::REGULAR), frequentFlyerPoints(0) {}
    
    User(const std::string& id, const std::string& n, const std::string& e, 
         UserTier t = UserTier::REGULAR, int points = 0)
        : userId(id), name(n), email(e), tier(t), frequentFlyerPoints(points) {}
    
    double getTierDiscount() const {
        switch (tier) {
            case UserTier::GOLD: return 0.15;
            case UserTier::SILVER: return 0.10;
            default: return 0.0;
        }
    }
    
    void addFrequentFlyerPoints(int points) {
        frequentFlyerPoints += points;
        updateTier();
    }
    
private:
    void updateTier() {
        if (frequentFlyerPoints >= 10000) tier = UserTier::GOLD;
        else if (frequentFlyerPoints >= 5000) tier = UserTier::SILVER;
        else tier = UserTier::REGULAR;
    }
};

// Booking class
class Booking {
public:
    std::string bookingId;
    std::string userId;
    std::string flightId;
    std::string passengerName;
    double price;
    std::chrono::system_clock::time_point bookingTime;
    MealType meal;
    int baggageWeight;
    bool isActive;
    
    // Priority for priority queue (higher priority = higher value)
    int priority;
    
    Booking() : price(0), meal(MealType::NONE), baggageWeight(0), isActive(true), priority(0) {}
    
    bool operator<(const Booking& other) const {
        return priority < other.priority;
    }
    
    bool operator>(const Booking& other) const {
        return priority > other.priority;
    }
    
    std::string toString() const {
        std::ostringstream oss;
        auto time_t = std::chrono::system_clock::to_time_t(bookingTime);
        oss << bookingId << "," << userId << "," << flightId << "," 
            << passengerName << "," << price << "," << time_t << ","
            << static_cast<int>(meal) << "," << baggageWeight << "," 
            << (isActive ? 1 : 0) << "," << priority;
        return oss.str();
    }
    
    static Booking fromString(const std::string& str) {
        Booking booking;
        std::istringstream iss(str);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(iss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 10) {
            booking.bookingId = tokens[0];
            booking.userId = tokens[1];
            booking.flightId = tokens[2];
            booking.passengerName = tokens[3];
            booking.price = std::stod(tokens[4]);
            
            std::time_t time_t = std::stol(tokens[5]);
            booking.bookingTime = std::chrono::system_clock::from_time_t(time_t);
            
            booking.meal = static_cast<MealType>(std::stoi(tokens[6]));
            booking.baggageWeight = std::stoi(tokens[7]);
            booking.isActive = std::stoi(tokens[8]) == 1;
            booking.priority = std::stoi(tokens[9]);
        }
        
        return booking;
    }
};

// Flight class
class Flight {
public:
    std::string flightId;
    std::string origin;
    std::string destination;
    std::string departureDate;
    std::string departureTime;
    int totalSeats;
    int availableSeats;
    double basePrice;
    mutable std::mutex flightMutex;
    
    Flight() : totalSeats(0), availableSeats(0), basePrice(0) {}
    
    Flight(const std::string& id, const std::string& orig, const std::string& dest,
           const std::string& date, const std::string& time, int seats, double price)
        : flightId(id), origin(orig), destination(dest), departureDate(date),
          departureTime(time), totalSeats(seats), availableSeats(seats), basePrice(price) {}
    
    // Copy constructor
    Flight(const Flight& other) 
        : flightId(other.flightId), origin(other.origin), destination(other.destination),
          departureDate(other.departureDate), departureTime(other.departureTime),
          totalSeats(other.totalSeats), availableSeats(other.availableSeats), basePrice(other.basePrice) {}
    
    // Move constructor
    Flight(Flight&& other) noexcept
        : flightId(std::move(other.flightId)), origin(std::move(other.origin)), 
          destination(std::move(other.destination)), departureDate(std::move(other.departureDate)),
          departureTime(std::move(other.departureTime)), totalSeats(other.totalSeats),
          availableSeats(other.availableSeats), basePrice(other.basePrice) {}
    
    // Copy assignment operator
    Flight& operator=(const Flight& other) {
        if (this != &other) {
            flightId = other.flightId;
            origin = other.origin;
            destination = other.destination;
            departureDate = other.departureDate;
            departureTime = other.departureTime;
            totalSeats = other.totalSeats;
            availableSeats = other.availableSeats;
            basePrice = other.basePrice;
        }
        return *this;
    }
    
    // Move assignment operator
    Flight& operator=(Flight&& other) noexcept {
        if (this != &other) {
            flightId = std::move(other.flightId);
            origin = std::move(other.origin);
            destination = std::move(other.destination);
            departureDate = std::move(other.departureDate);
            departureTime = std::move(other.departureTime);
            totalSeats = other.totalSeats;
            availableSeats = other.availableSeats;
            basePrice = other.basePrice;
        }
        return *this;
    }
    
    double calculateDynamicPrice(int daysToDepature) const {
        // Dynamic pricing based on seat availability and days to departure
        double occupancyRate = 1.0 - (static_cast<double>(availableSeats) / totalSeats);
        double demandSurge = occupancyRate * 200; // Up to 200% surge based on demand
        
        // Time-based pricing (closer to departure = higher price)
        double timeSurge = 0;
        if (daysToDepature <= 1) timeSurge = 100; // 100% surge
        else if (daysToDepature <= 3) timeSurge = 50; // 50% surge
        else if (daysToDepature <= 7) timeSurge = 25; // 25% surge
        else if (daysToDepature <= 14) timeSurge = 10; // 10% surge
        
        return basePrice * (1 + (demandSurge + timeSurge) / 100);
    }
    
    bool bookSeat() {
        std::lock_guard<std::mutex> lock(flightMutex);
        if (availableSeats > 0) {
            availableSeats--;
            return true;
        }
        return false;
    }
    
    void releaseSeat() {
        std::lock_guard<std::mutex> lock(flightMutex);
        if (availableSeats < totalSeats) {
            availableSeats++;
        }
    }
    
    std::string toString() const {
        std::ostringstream oss;
        oss << flightId << "," << origin << "," << destination << "," 
            << departureDate << "," << departureTime << "," << totalSeats << ","
            << availableSeats << "," << basePrice;
        return oss.str();
    }
    
    static Flight fromString(const std::string& str) {
        Flight flight;
        std::istringstream iss(str);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(iss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() >= 8) {
            flight.flightId = tokens[0];
            flight.origin = tokens[1];
            flight.destination = tokens[2];
            flight.departureDate = tokens[3];
            flight.departureTime = tokens[4];
            flight.totalSeats = std::stoi(tokens[5]);
            flight.availableSeats = std::stoi(tokens[6]);
            flight.basePrice = std::stod(tokens[7]);
        }
        
        return flight;
    }
};

// Main Airline Reservation System class
class AirlineReservationSystem {
private:
    std::map<std::string, Flight> flights;
    std::map<std::string, Booking> bookings;
    std::map<std::string, User> users;
    PriorityQueue<Booking> bookingQueue;
    std::mutex systemMutex;
    std::string dataDirectory;
    
    std::string generateBookingId() {
        static int counter = 1000;
        return "BK" + std::to_string(++counter);
    }
    
    int calculateDaysToDepature(const std::string& departureDate) {
        // For simplicity, assume random days (1-30) for demonstration
        // In a real system, you would parse the departureDate and calculate actual days
        (void)departureDate; // Suppress unused parameter warning
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(1, 30);
        return dis(gen);
    }
    
    double calculateBaggageFee(int weight) {
        if (weight <= 20) return 0;
        else if (weight <= 30) return 50;
        else return 50 + (weight - 30) * 10;
    }
    
    double calculateMealFee(MealType meal) {
        switch (meal) {
            case MealType::VEGETARIAN: return 15;
            case MealType::NON_VEGETARIAN: return 20;
            case MealType::VEGAN: return 18;
            default: return 0;
        }
    }
    
public:
    AirlineReservationSystem(const std::string& dataDir = "") : dataDirectory(dataDir) {
        initializeSystem();
    }
    
    void initializeSystem() {
        // Initialize with some sample flights
        flights.emplace("AA101", Flight("AA101", "New York", "Los Angeles", "2024-12-15", "08:00", 180, 450.0));
        flights.emplace("AA102", Flight("AA102", "Los Angeles", "New York", "2024-12-15", "14:00", 180, 450.0));
        flights.emplace("UA201", Flight("UA201", "Chicago", "Miami", "2024-12-16", "10:30", 150, 320.0));
        flights.emplace("UA202", Flight("UA202", "Miami", "Chicago", "2024-12-16", "16:45", 150, 320.0));
        flights.emplace("DL301", Flight("DL301", "Atlanta", "Seattle", "2024-12-17", "12:15", 200, 380.0));
        
        // Initialize sample users
        users["user1"] = User("user1", "John Doe", "john@email.com", UserTier::GOLD, 12000);
        users["user2"] = User("user2", "Jane Smith", "jane@email.com", UserTier::SILVER, 7500);
        users["user3"] = User("user3", "Bob Johnson", "bob@email.com", UserTier::REGULAR, 2000);
        
        loadDataFromFiles();
    }
    
    void displayMenu() {
        std::cout << "\n╔════════════════════════════════════════╗\n";
        std::cout << "║        AIRLINE RESERVATION SYSTEM        ║\n";
        std::cout << "╠══════════════════════════════════════════╣\n";
        std::cout << "║  1. Book a Ticket                        ║\n";
        std::cout << "║  2. Modify a Ticket                      ║\n";
        std::cout << "║  3. Cancel a Ticket                      ║\n";
        std::cout << "║  4. View Available Flights               ║\n";
        std::cout << "║  5. View My Bookings                     ║\n";
        std::cout << "║  6. Generate Reports                     ║\n";
        std::cout << "║  7. Multi-User Booking Simulation        ║\n";
        std::cout << "║  8. Register New User                    ║\n";
        std::cout << "║  9. Save Data                            ║\n";
        std::cout << "║  0. Exit                                 ║\n";
        std::cout << "╚══════════════════════════════════════════╝\n";
        std::cout << "Enter your choice: ";
    }
    
    void displayFlights() {
        std::lock_guard<std::mutex> lock(systemMutex);
        std::cout << "\n╔════════════════════════════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                                    AVAILABLE FLIGHTS                                       ║\n";
        std::cout << "╠════════════════════════════════════════════════════════════════════════════════════════╣\n";
        std::cout << "║ Flight ID │    Origin    │ Destination  │    Date    │  Time │ Available │ Base Price ║\n";
        std::cout << "╠═══════════╪══════════════╪══════════════╪════════════╪═══════╪═══════════╪════════════╣\n";
        
        for (const auto& [id, flight] : flights) {
            std::cout << "║ " << std::setw(9) << flight.flightId 
                     << " │ " << std::setw(12) << flight.origin
                     << " │ " << std::setw(12) << flight.destination
                     << " │ " << std::setw(10) << flight.departureDate
                     << " │ " << std::setw(5) << flight.departureTime
                     << " │ " << std::setw(9) << flight.availableSeats
                     << " │ $" << std::setw(9) << std::fixed << std::setprecision(2) << flight.basePrice << " ║\n";
        }
        std::cout << "╚════════════════════════════════════════════════════════════════════════════════════════╝\n";
    }
    
    std::string bookTicket(const std::string& userId, const std::string& flightId, 
                          const std::string& passengerName, MealType meal = MealType::NONE, 
                          int baggageWeight = 20) {
        std::lock_guard<std::mutex> lock(systemMutex);
        
        auto flightIt = flights.find(flightId);
        if (flightIt == flights.end()) {
            return "ERROR: Flight not found";
        }
        
        auto userIt = users.find(userId);
        if (userIt == users.end()) {
            return "ERROR: User not found";
        }
        
        Flight& flight = flightIt->second;
        if (!flight.bookSeat()) {
            return "ERROR: No seats available";
        }
        
        // Calculate dynamic price
        int daysToDepature = calculateDaysToDepature(flight.departureDate);
        double dynamicPrice = flight.calculateDynamicPrice(daysToDepature);
        
        // Apply user tier discount
        double discount = userIt->second.getTierDiscount();
        dynamicPrice *= (1 - discount);
        
        // Add meal and baggage fees
        double mealFee = calculateMealFee(meal);
        double baggageFee = calculateBaggageFee(baggageWeight);
        double totalPrice = dynamicPrice + mealFee + baggageFee;
        
        // Create booking
        Booking booking;
        booking.bookingId = generateBookingId();
        booking.userId = userId;
        booking.flightId = flightId;
        booking.passengerName = passengerName;
        booking.price = totalPrice;
        booking.bookingTime = std::chrono::system_clock::now();
        booking.meal = meal;
        booking.baggageWeight = baggageWeight;
        booking.isActive = true;
        booking.priority = static_cast<int>(userIt->second.tier) * 100; // Higher tier = higher priority
        
        bookings[booking.bookingId] = booking;
        bookingQueue.push(booking);
        
        // Add frequent flyer points
        userIt->second.addFrequentFlyerPoints(static_cast<int>(totalPrice / 10));
        
        std::ostringstream result;
        result << "SUCCESS: Booking confirmed!\n";
        result << "Booking ID: " << booking.bookingId << "\n";
        result << "Flight: " << flightId << " (" << flight.origin << " → " << flight.destination << ")\n";
        result << "Passenger: " << passengerName << "\n";
        result << "Base Price: $" << std::fixed << std::setprecision(2) << dynamicPrice << "\n";
        if (mealFee > 0) result << "Meal Fee: $" << mealFee << "\n";
        if (baggageFee > 0) result << "Baggage Fee: $" << baggageFee << "\n";
        if (discount > 0) result << "Tier Discount: " << (discount * 100) << "%\n";
        result << "Total Price: $" << totalPrice << "\n";
        result << "Days to Departure: " << daysToDepature << "\n";
        
        return result.str();
    }
    
    std::string modifyTicket(const std::string& bookingId, const std::string& newFlightId = "",
                           const std::string& newPassengerName = "", MealType newMeal = MealType::NONE,
                           int newBaggageWeight = -1) {
        std::lock_guard<std::mutex> lock(systemMutex);
        
        auto bookingIt = bookings.find(bookingId);
        if (bookingIt == bookings.end() || !bookingIt->second.isActive) {
            return "ERROR: Booking not found or inactive";
        }
        
        Booking& booking = bookingIt->second;
        Flight* oldFlight = &flights[booking.flightId];
        
        // If changing flight
        if (!newFlightId.empty() && newFlightId != booking.flightId) {
            auto newFlightIt = flights.find(newFlightId);
            if (newFlightIt == flights.end()) {
                return "ERROR: New flight not found";
            }
            
            Flight& newFlight = newFlightIt->second;
            if (!newFlight.bookSeat()) {
                return "ERROR: No seats available on new flight";
            }
            
            // Release seat from old flight
            oldFlight->releaseSeat();
            
            // Recalculate price for new flight
            int daysToDepature = calculateDaysToDepature(newFlight.departureDate);
            double newPrice = newFlight.calculateDynamicPrice(daysToDepature);
            
            auto userIt = users.find(booking.userId);
            if (userIt != users.end()) {
                newPrice *= (1 - userIt->second.getTierDiscount());
            }
            
            booking.flightId = newFlightId;
            booking.price = newPrice;
        }
        
        // Update passenger name
        if (!newPassengerName.empty()) {
            booking.passengerName = newPassengerName;
        }
        
        // Update meal
        if (newMeal != MealType::NONE) {
            booking.meal = newMeal;
        }
        
        // Update baggage
        if (newBaggageWeight >= 0) {
            booking.baggageWeight = newBaggageWeight;
        }
        
        // Recalculate total price with new add-ons
        double mealFee = calculateMealFee(booking.meal);
        double baggageFee = calculateBaggageFee(booking.baggageWeight);
        booking.price += mealFee + baggageFee;
        
        return "SUCCESS: Booking modified successfully!\nNew total price: $" + 
               std::to_string(booking.price);
    }
    
    std::string cancelTicket(const std::string& bookingId) {
        std::lock_guard<std::mutex> lock(systemMutex);
        
        auto bookingIt = bookings.find(bookingId);
        if (bookingIt == bookings.end() || !bookingIt->second.isActive) {
            return "ERROR: Booking not found or already cancelled";
        }
        
        Booking& booking = bookingIt->second;
        Flight& flight = flights[booking.flightId];
        
        // Release the seat
        flight.releaseSeat();
        
        // Calculate refund (basic logic - 80% refund)
        double refund = booking.price * 0.8;
        booking.isActive = false;
        
        return "SUCCESS: Booking cancelled!\nRefund amount: $" + 
               std::to_string(refund);
    }
    
    void viewBookings(const std::string& userId) {
        std::lock_guard<std::mutex> lock(systemMutex);
        
        std::cout << "\n╔══════════════════════════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                                    YOUR BOOKINGS                                         ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════════════════════════════╝\n";
        
        bool found = false;
        for (const auto& [id, booking] : bookings) {
            if (booking.userId == userId && booking.isActive) {
                found = true;
                const Flight& flight = flights.at(booking.flightId);
                
                std::cout << "\n┌─ Booking ID: " << booking.bookingId << " ─────────────────────────────────────────┐\n";
                std::cout << "│ Flight: " << booking.flightId << " (" << flight.origin << " → " << flight.destination << ")\n";
                std::cout << "│ Passenger: " << booking.passengerName << "\n";
                std::cout << "│ Date: " << flight.departureDate << " Time: " << flight.departureTime << "\n";
                std::cout << "│ Meal: ";
                switch (booking.meal) {
                    case MealType::VEGETARIAN: std::cout << "Vegetarian"; break;
                    case MealType::NON_VEGETARIAN: std::cout << "Non-Vegetarian"; break;
                    case MealType::VEGAN: std::cout << "Vegan"; break;
                    default: std::cout << "None"; break;
                }
                std::cout << "\n│ Baggage: " << booking.baggageWeight << " kg\n";
                std::cout << "│ Total Price: $" << std::fixed << std::setprecision(2) << booking.price << "\n";
                std::cout << "└──────────────────────────────────────────────────────────────────────────────────┘\n";
            }
        }
        
        if (!found) {
            std::cout << "No active bookings found for user: " << userId << std::endl;
        }
    }
    
    void generateReports() {
        std::lock_guard<std::mutex> lock(systemMutex);
        
        std::cout << "\n╔══════════════════════════════════════════════════════════════════════════════════════╗\n";
        std::cout << "║                                      REPORTS                                              ║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════════════════════════════╝\n";
        
        // Most popular routes
        std::map<std::string, int> routePopularity;
        for (const auto& [id, booking] : bookings) {
            if (booking.isActive) {
                const Flight& flight = flights.at(booking.flightId);
                std::string route = flight.origin + " → " + flight.destination;
                routePopularity[route]++;
            }
        }
        
        std::cout << "\nMost Popular Routes:\n";
        std::cout << "────────────────────────────────────\n";
        for (const auto& [route, count] : routePopularity) {
            std::cout << route << ": " << count << " bookings\n";
        }
        
        // Busiest flights
        std::map<std::string, int> flightBookings;
        for (const auto& [id, booking] : bookings) {
            if (booking.isActive) {
                flightBookings[booking.flightId]++;
            }
        }
        
        std::cout << "\nBusiest Flights:\n";
        std::cout << "────────────────────────────────────\n";
        for (const auto& [flightId, count] : flightBookings) {
            const Flight& flight = flights.at(flightId);
            double occupancy = (static_cast<double>(flight.totalSeats - flight.availableSeats) / flight.totalSeats) * 100;
            std::cout << flightId << " (" << flight.origin << " → " << flight.destination << "): " 
                     << count << " bookings, " << std::fixed << std::setprecision(1) << occupancy << "% occupied\n";
        }
        
        // Revenue report
        double totalRevenue = 0;
        for (const auto& [id, booking] : bookings) {
            if (booking.isActive) {
                totalRevenue += booking.price;
            }
        }
        
        std::cout << "\nTotal Revenue: $" << std::fixed << std::setprecision(2) << totalRevenue << std::endl;
    }
    
    void simulateMultiUserBooking() {
        std::cout << "\nStarting multi-user booking simulation...\n";
        std::cout << "Simulating 5 users trying to book the same flight simultaneously...\n";
        
        std::vector<std::thread> threads;
        std::string targetFlightId = "AA101"; // Popular flight
        
        for (int i = 1; i <= 5; i++) {
            threads.emplace_back([this, i, targetFlightId]() {
                std::string userId = "user" + std::to_string((i % 3) + 1); // Use existing users
                std::string passengerName = "Passenger_" + std::to_string(i);
                
                // Add some random delay to simulate real-world timing
                std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 100));
                
                std::string result = this->bookTicket(userId, targetFlightId, passengerName, 
                                                    MealType::VEGETARIAN, 25);
                
                std::lock_guard<std::mutex> lock(this->systemMutex);
                std::cout << "Thread " << i << " result: " << 
                    (result.find("SUCCESS") != std::string::npos ? "BOOKING SUCCESSFUL" : "BOOKING FAILED") 
                    << std::endl;
            });
        }
        
        // Wait for all threads to complete
        for (auto& thread : threads) {
            thread.join();
        }
        
        std::cout << "Multi-user simulation completed!\n";
        std::cout << "Remaining seats on " << targetFlightId << ": " << flights[targetFlightId].availableSeats << std::endl;
    }
    
    void registerUser() {
        std::string userId, name, email;
        std::cout << "Enter User ID: ";
        std::cin >> userId;
        std::cout << "Enter Name: ";
        std::cin.ignore();
        std::getline(std::cin, name);
        std::cout << "Enter Email: ";
        std::cin >> email;
        
        users[userId] = User(userId, name, email);
        std::cout << "User registered successfully!" << std::endl;
    }
    
    void saveDataToFiles() {
        // Save flights
        std::ofstream flightFile("flights.txt");
        for (const auto& [id, flight] : flights) {
            flightFile << flight.toString() << std::endl;
        }
        flightFile.close();
        
        // Save bookings
        std::ofstream bookingFile("bookings.txt");
        for (const auto& [id, booking] : bookings) {
            bookingFile << booking.toString() << std::endl;
        }
        bookingFile.close();
        
        // Save users
        std::ofstream userFile("users.txt");
        for (const auto& [id, user] : users) {
            userFile << user.userId << "," << user.name << "," << user.email << ","
                    << static_cast<int>(user.tier) << "," << user.frequentFlyerPoints << std::endl;
        }
        userFile.close();
        
        std::cout << "Data saved successfully!" << std::endl;
    }
    
    void loadDataFromFiles() {
        // Load flights
        std::ifstream flightFile("flights.txt");
        std::string line;
        while (std::getline(flightFile, line)) {
            Flight flight = Flight::fromString(line);
            if (!flight.flightId.empty()) {
                flights.emplace(flight.flightId, std::move(flight));
            }
        }
        flightFile.close();
        
        // Load bookings
        std::ifstream bookingFile("bookings.txt");
        while (std::getline(bookingFile, line)) {
            Booking booking = Booking::fromString(line);
            if (!booking.bookingId.empty()) {
                bookings[booking.bookingId] = booking;
                if (booking.isActive) {
                    bookingQueue.push(booking);
                }
            }
        }
        bookingFile.close();
        
        // Load users
        std::ifstream userFile("users.txt");
        while (std::getline(userFile, line)) {
            std::istringstream iss(line);
            std::string token;
            std::vector<std::string> tokens;
            
            while (std::getline(iss, token, ',')) {
                tokens.push_back(token);
            }
            
            if (tokens.size() >= 5) {
                User user(tokens[0], tokens[1], tokens[2], 
                         static_cast<UserTier>(std::stoi(tokens[3])), 
                         std::stoi(tokens[4]));
                users[user.userId] = user;
            }
        }
        userFile.close();
    }
    
    void run() {
        int choice;
        std::string userId, flightId, passengerName, bookingId;
        
        std::cout << "Welcome to the Airline Reservation System!" << std::endl;
        
        while (true) {
            displayMenu();
            std::cin >> choice;
            
            switch (choice) {
                case 1: {
                    std::cout << "Enter User ID: ";
                    std::cin >> userId;
                    std::cout << "Enter Flight ID: ";
                    std::cin >> flightId;
                    std::cout << "Enter Passenger Name: ";
                    std::cin.ignore();
                    std::getline(std::cin, passengerName);
                    
                    int mealChoice, baggageWeight;
                    std::cout << "Select Meal (0=None, 1=Vegetarian, 2=Non-Vegetarian, 3=Vegan): ";
                    std::cin >> mealChoice;
                    std::cout << "Enter Baggage Weight (kg): ";
                    std::cin >> baggageWeight;
                    
                    MealType meal = static_cast<MealType>(mealChoice);
                    std::string result = bookTicket(userId, flightId, passengerName, meal, baggageWeight);
                    std::cout << "\n" << result << std::endl;
                    break;
                }
                case 2: {
                    std::cout << "Enter Booking ID: ";
                    std::cin >> bookingId;
                    std::cout << "Enter New Flight ID (or press Enter to skip): ";
                    std::cin.ignore();
                    std::getline(std::cin, flightId);
                    if (flightId.empty()) flightId = "";
                    
                    std::string result = modifyTicket(bookingId, flightId);
                    std::cout << "\n" << result << std::endl;
                    break;
                }
                case 3: {
                    std::cout << "Enter Booking ID: ";
                    std::cin >> bookingId;
                    std::string result = cancelTicket(bookingId);
                    std::cout << "\n" << result << std::endl;
                    break;
                }
                case 4:
                    displayFlights();
                    break;
                case 5: {
                    std::cout << "Enter User ID: ";
                    std::cin >> userId;
                    viewBookings(userId);
                    break;
                }
                case 6:
                    generateReports();
                    break;
                case 7:
                    simulateMultiUserBooking();
                    break;
                case 8:
                    registerUser();
                    break;
                case 9:
                    saveDataToFiles();
                    break;
                case 0:
                    std::cout << "Thank you for using the Airline Reservation System!" << std::endl;
                    saveDataToFiles();
                    return;
                default:
                    std::cout << "Invalid choice. Please try again." << std::endl;
            }
            
            std::cout << "\nPress Enter to continue...";
            std::cin.ignore();
            std::cin.get();
        }
    }
};

int main() {
    try {
        AirlineReservationSystem system;
        system.run();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
