#define BOOST_ASIO_HAS_IO_URING 1
#define BUFFER_SIZE 10

#include <boost/asio.hpp>
#include <iostream>
#include <vector>
#include <array>

using namespace std;

int main() {
    boost::asio::io_context io_context;

    vector<char> results;

    array<char, BUFFER_SIZE> buffer1;
    array<char, BUFFER_SIZE> buffer2;

    boost::asio::stream_file file1(io_context, "1.txt", boost::asio::stream_file::read_only);
    boost::asio::stream_file file2(io_context, "2.txt", boost::asio::stream_file::read_only);

    auto handler = [&](const boost::system::error_code& ec, size_t n, array<char, BUFFER_SIZE>& buffer) {
        if (!ec) {
            results.insert(results.end(), buffer.begin(), buffer.begin() + n);
        }
    };

    file1.async_read_some(
         boost::asio::buffer(buffer1),
         [&](const boost::system::error_code& ec, size_t n) {
              handler(ec, n, buffer1);
         }
    );

    file2.async_read_some(
         boost::asio::buffer(buffer2),
         [&](const boost::system::error_code& ec, size_t n) {
              handler(ec, n, buffer2);
         }
    );

    io_context.run();

    cout << "Vector contents: ";
    for (char c : results) {
         cout << c;
    }
    cout << endl;

    return 0;
}
