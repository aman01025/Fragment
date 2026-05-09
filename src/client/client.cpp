#include <iostream>
#include <thread>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

void readMessage(tcp::socket& socket) {
    try {
        while (true) {
            char buffer[1024];
            size_t length = socket.read_some(boost::asio::buffer(buffer));

            std::cout << "\nServer: ";
            std::cout.write(buffer, length);
            std::cout << "\n" << std::flush;
        }
    } catch (...) {
        std::cout << "\nServer disconnected.\n";
    }
}

void writeMessage(tcp::socket& socket) {
    try {
        while (true) {
            std::string msg;
            std::getline(std::cin, msg);

            boost::asio::write(socket, boost::asio::buffer(msg));
        }
    } catch (...) {}
}

int main() {
    try {
        boost::asio::io_context io;

        tcp::socket socket(io);

        tcp::resolver resolver(io);
        auto endpoints = resolver.resolve("127.0.0.1", "8080");

        boost::asio::connect(socket, endpoints);

        std::cout << "Connected to server!\n";

        std::thread reader(readMessage, std::ref(socket));
        std::thread writer(writeMessage, std::ref(socket));

        reader.join();
        writer.join();
    }
    catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}