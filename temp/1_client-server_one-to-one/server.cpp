#include <iostream>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

int main() {
    try {
        boost::asio::io_context io;

        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 8080));
        std::cout << "Server listening on port 8080...\n";

        tcp::socket socket(io);
        acceptor.accept(socket);

        std::cout << "Client connected!\n";

        std::string message = "Hello from server!";
        boost::asio::write(socket, boost::asio::buffer(message));

        std::cout << "Message sent. Closing connection.\n";
    }
    catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}