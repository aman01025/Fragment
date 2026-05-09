#include <iostream>
#include <thread>
#include <memory>
#include <boost/asio.hpp>


constexpr uint16_t SERVER_PORT = 8080;

using boost::asio::ip::tcp;

#if 1
class Session : public std::enable_shared_from_this<Session> {
    tcp::socket socket_;
    std::array<char, 1024> buffer_;
    std::string input_;
    
    public:
    Session(tcp::socket socket) : socket_(std::move(socket)) {}
    
    void start() {
        readMessage();
        writeMessage();
    }

    private:
    void readMessage();
    void writeMessage();
    
};

void Session::readMessage() {
    auto self = shared_from_this();
    socket_.async_read_some(
        boost::asio::buffer(buffer_), 
        [this, self](boost::system::error_code ec, size_t length) {
            if (!ec) {
                std::cout << "\nClient: ";
                std::cout.write(buffer_.data(), length);
                std::cout << "\n> " << std::flush;
                readMessage(); // keep reading
            } 
        }
    );
}


void Session::writeMessage() {
    auto self = shared_from_this();
    std::getline(std::cin, input_);
    boost::asio::async_write(socket_, boost::asio::buffer(input_), 
    [this, self](boost::system::error_code ec, size_t) {
        if (!ec) { writeMessage(); // keep writing
    }
}
);
}

class Server
{
    tcp::acceptor acceptor_;
    
    public:
    Server(boost::asio::io_context& io_context, uint16_t port)
    : acceptor_(io_context, tcp::endpoint(tcp::v4(), port))
    {
        std::cout << "Server is running. Waiting to accept clients...";
        do_accept();
    }
    
    private:
    void do_accept()
    {
        acceptor_.async_accept(
            [this](boost::system::error_code ec, tcp::socket socket)
            {
                if (!ec)
                {
                std::make_shared<Session>(std::move(socket))->start();
            }
            do_accept();
        });
    }
};
#endif

int main()
{
    try
    {
        boost::asio::io_context io;
        Server s(io, SERVER_PORT);
        io.run();
    }
    catch (std::exception &e)
    {
        std::cerr << "Exception in the main server: " << e.what() << "\n";
    }

    return 0;
}