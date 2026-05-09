#include <iostream>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

int main() {
    try {
        boost::asio::io_context io;

        tcp::socket socket(io);

        tcp::resolver resolver(io);
        auto endpoints = resolver.resolve("127.0.0.1", "8080");

        boost::asio::connect(socket, endpoints);

        std::cout << "Connected to server!\n";

        char buffer[1024];
        size_t length = socket.read_some(boost::asio::buffer(buffer));

        std::cout << "Received: ";
        std::cout.write(buffer, length);
        std::cout << std::endl;
    }
    catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}