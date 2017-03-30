# Server-Client-Chat-Room
CSCI 3750 Advanced Unix Project 2

# How to run (using Qt Creator)

The easiest way to run this would simply be to install Qt Creator and build the code. (I used Qt Creator 4.2.1 and Qt libraries version 5.8, but Qt seems to be really good with backwards compatibility).

### Steps

1. Make sure you are on Linux (or other Unix system that supports system calls like "socket" and "select")

2. In the project's run configuration for the client executable, make sure the **Run in Terminal** box is checked, as Qt Creator does not have stdin support for the output window yet.

3. Run the server executable first
    * The clients will exit immediately if there is no server available

4. Run the client(s)
    * Theoretically, there is no limit to the number of supported clients
    * The client will ask for the IP address of the server, enter 127.0.0.1 if you are running this on the same machine.
        * Little error checking is done to ensure the IP address is available and properly formed.


# Client operations supported

Note: any example commands given below are meant to be typed in the client application's terminal as a logged in user.

Logged in user means the server is already running, you are running the client application, you have typed in the server's IP to the client, and the connection was successful.

### Broadcast a message

Simply type any message that doesn't begin with the "/" character and it will be broadcast to all clients connected to the server.

**For example:**

If your name is "username" and you type ```This is my message```.

```username: This is my message``` will be displayed to every client.

### List all clients in the chat room

Type ```/who``` as a client

The response will be ```Clients: clientUserName1, cleverUserName, whoInvitedThisPerson```

### Send a private message

After learning who is in the chat room, maybe you'd like to send one of them a message. Using the usernames printed during ```/who```, you can send one client a private message.

The syntax is **/msg usernameToSendMessageTo YourMessageHere**.

For example, if you type:

```/msg iAmGroot How are you today?```

The user **iAmGroot** will have the following displayed on their terminal:

```Private message from user: whoInvitedThisPerson: How are you today?```

### Change your name

To update your username, type a command like ```/name thisUsernameIsWayBetterThanTheLastOne``` which will replace your username with the one you type provided it isn't already taken.

### Shutdown the client

Simply type ```/quit``` to shutdown only your client.

Do not give quit any arguments, as this will result in an invalid option (quit is a task local to the client, whereas message parsing is done serverside).

### Shutdown the chat server and all clients

This requries a password. The password is hard coded (the best right?) and is **topSecret**. No actually, the password is **topSecret** (sorry).

Typing ```/shutdown topSecret``` will shutdown your client, all other clients, and finally the server itself.


# Resources

[C Internet Sockets](http://www.thegeekstuff.com/2011/12/c-socket-programming)

[More C Internet Sockets](http://www.binarytides.com/socket-programming-c-linux-tutorial/)

[Multiple Clients with 1 socket](http://www.geeksforgeeks.org/socket-programming-in-cc-handling-multiple-clients-on-server-without-multi-threading/)