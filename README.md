# C++ Circular Buffer (Ring Buffer) for Embedded Systems

A lightweight, robust, and safe Circular Buffer implementation written in C++ specifically designed for embedded systems logic.

## 🚀 Features
- **Encapsulation:** Uses C++ Class structure to protect buffer integrity (Private/Public separation).
- **Safety:** Prevents buffer overflow and manages wrap-around logic automatically.
- **Efficiency:** Uses **Static Memory Allocation** (no `malloc`/`new`), preventing heap fragmentation risks common in embedded contexts.
- **Driver Silence:** The class handles logic silently returning `bool` status, leaving logging/printing to the application layer.

## 🛠️ How It Works
The buffer manages two indices:
- **Head:** Points to where the next data will be written.
- **Tail:** Points to where the next data will be read.
- **Logic:** It uses the `(N-1)` rule to distinguish between full and empty states.

## 💻 Example Usage

```cpp
CircularBuffer myBuf;

// Write data
if (myBuf.put(42)) {
    // Success
} else {
    // Buffer Full Strategy handled here
}

// Read data
uint8_t data;
if (myBuf.get(data)) {
    // 'data' now holds the value
}
```

## 🧪 Testing
The `main.cpp` includes a stress test that attempts to write more data than the buffer capacity (Buffer Size + 5) to demonstrate the **overflow protection** mechanism.

## 📝 License
Open source. Feel free to use in your projects.
