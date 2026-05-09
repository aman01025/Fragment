#include <iostream>
#include <thread>
#include <boost/asio.hpp>

using boost::asio::ip::tcp;

void readMessage(tcp::socket& socket) {
    try {
        while (true) {
            char buffer[1024];
            size_t length = socket.read_some(boost::asio::buffer(buffer));

            std::cout << "\nClient: ";
            std::cout.write(buffer, length);
            std::cout << "\n" << std::flush;
        }
    } catch (...) {
        std::cout << "\nClient disconnected.\n";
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

        tcp::acceptor acceptor(io, tcp::endpoint(tcp::v4(), 8080));
        std::cout << "Server listening on port 8080...\n";

        tcp::socket socket(io);
        acceptor.accept(socket);

        std::cout << "Client connected!\n";

        std::thread reader(readMessage, std::ref(socket));
        std::thread writer(writeMessage, std::ref(socket));

        reader.join();
        writer.join();
    }
    catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }
}