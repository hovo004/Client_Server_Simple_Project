"There are incomplete parts in the code that need to be fixed."

Chat Application

This is a simple console-based chat application built in C, consisting of a server and a client. The application allows multiple clients to connect to a single server and send messages to each other. Messages can be sent directly to a specific user or broadcast to all connected clients.

Features
Multi-client support: The server can handle up to 10 concurrent client connections.

Direct messaging: Clients can send private messages to other clients by specifying the recipient's name.

Broadcast messaging: Clients can send a message that is broadcast to all other connected clients.

Poll-based I/O: The application uses the poll() system call to handle multiple clients efficiently without blocking, making the server responsive to new connections and messages simultaneously.

Error handling: The code includes basic error handling for system calls like socket(), bind(), listen(), connect(), accept(), send(), and recv().

Graceful disconnection: Clients can disconnect from the server, and the server handles their departure, freeing up the slot for a new client.

Getting Started
Prerequisites
To compile and run this application, you need:

A C compiler (like gcc).

A Unix-like operating system (Linux, macOS, etc.).

Compilation
Open your terminal and navigate to the directory containing the server.c and client.c files. Compile each file separately using the following commands:

Bash

# Compile the server
gcc server.c -o server

# Compile the client
gcc client.c -o client
This will create two executable files: server and client.

Running the Application
Start the Server:
In your terminal, run the server executable. The server will start listening for connections on port 8080.

Bash

./server
You should see a message indicating that the server is listening.

Start the Client(s):
Open a new terminal window for each client you want to connect. Run the client executable in each of these windows.

Bash

./client
The client will attempt to connect to the server and prompt you to enter a name for registration.

Usage
Client Interface
Once connected, the client provides a simple menu for interaction:

Input (0) For Direct
      (1) For Write
      (2) For exit (Disconnect)
Input 0 (Direct): This option checks for and displays any direct messages or broadcast messages you have received.

Input 1 (Write): This is for sending messages. The client will first prompt you for a destination name.

To send a direct message to a user, type their registered name.

To send a broadcast message to all users, the code implicitly handles this if the recipient name is not found. However, there's a minor bug in the provided code where a name must be entered. A future improvement would be to use a special keyword for broadcasting.
After entering the name, you'll be prompted to type your message.

Input 2 (Exit): This option disconnects the client from the server and exits the program.

Code Structure
server.c
main(): Initializes the server socket, binds it to a port (8080), and enters a loop to accept new clients and handle communication using poll().

Accept(): Handles new client connections. It accepts a connection, sends a confirmation, receives the client's name, and registers the new client. It uses poll() to avoid blocking on accept().

recv_and_send(): The core of the server's communication loop. It uses poll() to check for incoming data from all connected clients. When data is available, it reads the message and either sends it to a specific client or broadcasts it to all, depending on the recipient's name provided.

find_acc_index(): A helper function to find a client's index in the clients array based on their name.

disconnect(): A utility function to handle a client's disconnection, closing their socket and clearing their information from the clients array.

client.c
main(): Initializes the client socket, connects to the server (127.0.0.1 on port 8080), and enters a loop to display the menu and handle user input.

connect_to_server(): Handles the connection process. It creates a socket, connects to the server, and uses poll() to wait for a connection acknowledgment.

send_name(): Manages the registration process. It sends the client's chosen name to the server and waits for a confirmation.

send_dst_and_msg(): Prompts the user with the main menu and handles sending messages to the server or checking for incoming messages.

handler_SIGPIPE(): A signal handler to catch SIGPIPE errors, which can occur if the client tries to write to a socket that has been closed by the server.

Future Improvements
User-friendly broadcast: Implement a specific keyword (e.g., * or all) for broadcasting messages without needing to know a recipient's name.

Enhanced UI: Use a library like ncurses to create a more interactive, split-screen console interface.

Persistent chat history: Implement a way to store chat messages on the server, so new clients can see recent activity.

Private messaging improvements: Add a check to ensure the recipient name for a direct message exists before sending the message.

Better error handling: Implement more robust error handling and feedback for users.

exit command: Fix the client to properly send an exit message to the server, so the server can gracefully handle the disconnection and inform other users. The current implementation simply closes the client.
