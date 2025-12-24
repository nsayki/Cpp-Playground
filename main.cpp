#include <iostream>
#include <cstdint>
#include <cstdlib> // For rand() and srand()
#include <ctime>   // For time()

using namespace std;

// Define the buffer size here for easy modification
// In embedded systems, using a macro or 'constexpr' is standard to avoid dynamic allocation.
#define BUFFER_SIZE 20

class CircularBuffer
{
    // PRIVATE MEMBERS (Encapsulated Data)
    // No one outside this class can touch these variables directly.
    private: 
        uint8_t buffer[BUFFER_SIZE]; // Statically allocated buffer memory
        uint8_t head;     // Write index (Head)
        uint8_t tail;     // Read index (Tail)
        uint8_t max_size; // Buffer capacity

    public:
        // CONSTRUCTOR
        // Initializes the class members when the object is instantiated
        CircularBuffer() 
        {
            head = 0;
            tail = 0;
            max_size = BUFFER_SIZE; 
        }

        // Method to add data to the buffer (Write)
        // Returns: 'true' on success, 'false' if buffer is full
        bool put(uint8_t data) 
        {
            // Calculate the next write position using modulo arithmetic
            // This handles the wrap-around automatically (e.g., index 19 -> 0)
            uint8_t next_head = (head + 1) % max_size;

            // Check if the buffer is full
            // If the next position is where the tail is, we cannot write (Buffer Full Strategy: Reject)
            if (next_head == tail) 
            {
                return false; 
            }

            // Write the data to the current head position
            buffer[head] = data;

            // Update the head index to the next position
            head = next_head;

            return true;
        }

        // Method to read data from the buffer (Read)
        // Returns: 'true' if data is read successfully, 'false' if buffer is empty
        bool get(uint8_t &data) 
        {
            // 1. Check if the buffer is empty
            // If head and tail are at the same position, there is no data to read
            if (head == tail) 
            {
                return false;
            }

            // 2. Read the data from the tail position
            // Since 'data' is passed by reference (&), this updates the variable in main() directly
            data = buffer[tail];

            // 3. Move the tail forward
            // Update the tail index using modulo arithmetic (circular wrap-around)
            tail = (tail + 1) % max_size;

            return true;
        }
};

int main()
{
    // Seed the random number generator so we get different numbers each run
    srand(time(NULL));
    
    CircularBuffer xCreateBuffer; 

    // Randomly decide how many items to add.
    // We try adding up to BUFFER_SIZE + 5 items to explicitly test the overflow protection logic.
    int data_count_to_add = (rand() % (BUFFER_SIZE + 5)) + 1;
    
    cout << "--- Attempting to add " << data_count_to_add << " items ---" << endl;

    // --- WRITING PHASE ---
    for (int i = 0; i < data_count_to_add; i++)
    {
        // Generate random data (0-100)
        uint8_t random_data = rand() % 100;

        if (xCreateBuffer.put(random_data))
        {
            // Success: Cast uint8_t to int to print numeric value instead of ASCII char
            cout << "Put: " << (int)random_data << endl;
        }
        else
        {
            // Failure: Buffer is full
            cout << "Buffer Full! Could not write: " << (int)random_data << endl;
            // We break here because if it's full now, it will be full in the next iteration too.
            break; 
        }
    }

    cout << "\n--- Reading from Buffer ---" << endl;

    // --- READING PHASE ---
    uint8_t received_data;
    // Keep reading until the buffer is empty (get returns false)
    while(xCreateBuffer.get(received_data)) 
    {
        cout << "Get: " << (int)received_data << endl;
    }

    cout << "\n--- End of Program ---" << endl;

    return 0;
}