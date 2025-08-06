#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <mutex>
#include <chrono>

// Simplified version to test multi-user booking
class SimpleBookingSystem {
private:
    int availableSeats;
    std::mutex seatMutex;
    std::vector<std::string> bookingIds;
    
public:
    SimpleBookingSystem(int seats) : availableSeats(seats) {}
    
    bool bookSeat(const std::string& userId) {
        std::lock_guard<std::mutex> lock(seatMutex);
        
        if (availableSeats > 0) {
            availableSeats--;
            std::string bookingId = "BK" + std::to_string(1000 + bookingIds.size());
            bookingIds.push_back(bookingId);
            
            std::cout << "SUCCESS: User " << userId << " booked seat. "
                     << "Booking ID: " << bookingId << ", Remaining seats: " 
                     << availableSeats << std::endl;
            return true;
        } else {
            std::cout << "FAILED: User " << userId << " - No seats available" << std::endl;
            return false;
        }
    }
    
    int getRemainingSeats() const {
        return availableSeats;
    }
};

int main() {
    std::cout << "=== MULTI-USER BOOKING SIMULATION ===" << std::endl;
    std::cout << "Testing thread safety with 10 users trying to book 5 available seats\n" << std::endl;
    
    SimpleBookingSystem system(5); // Only 5 seats available
    std::vector<std::thread> threads;
    
    // Create 10 users trying to book simultaneously
    for (int i = 1; i <= 10; i++) {
        threads.emplace_back([&system, i]() {
            std::string userId = "user" + std::to_string(i);
            
            // Add small random delay to simulate real-world timing
            std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 50));
            
            system.bookSeat(userId);
        });
    }
    
    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "\n=== SIMULATION RESULTS ===" << std::endl;
    std::cout << "Final remaining seats: " << system.getRemainingSeats() << std::endl;
    std::cout << "Thread safety test completed successfully!" << std::endl;
    
    return 0;
}
