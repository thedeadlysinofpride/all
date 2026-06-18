#include <asio.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/tcp.hpp>
#include <asio/registered_buffer.hpp>
#include <cstddef>
#include <exception>
#include <iostream>

using asio::ip::tcp;

int main() {
  try {
    asio::io_context io;

    tcp::endpoint endpoint(tcp::v4(), 8080);

    tcp::acceptor acceptor(io, endpoint);

    std::cout << "Server running on port 8080...\n";

    while (true) {
      tcp::socket socket(io);

      acceptor.accept(socket);

      std::cout << "Client connected\n";

      char data[1024];
      size_t length = socket.read_some(asio::buffer(data));

      std::cout << "Received: " << std::string(data, length) << "\n";

      std::string response = "HTTP/1.1 200 OK\r\n"
                             "Content-Length: 12\r\n"
                             "Content-Type: text/plain\r\n\r\n"
                             "Hello World";

      asio::write(socket, asio::buffer(response));
    }
  } catch (std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
  }
}
