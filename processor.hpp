#include <boost/asio.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <iostream>

namespace beast = boost::beast; // from <boost/beast.hpp>
namespace http = beast::http;   // from <boost/beast/http.hpp>
namespace asio = boost::asio;   // from <boost/asio.hpp>

inline http::parser<true, boost::beast::http::string_body> request_parser =
    http::parser<true, boost::beast::http::string_body>();

inline http::parser<false, boost::beast::http::string_body> response_parser =
    http::parser<false, boost::beast::http::string_body>();

inline beast::multi_buffer request_buffer;
inline beast::multi_buffer response_buffer;

inline void process_ssl_write(unsigned char *bytes, unsigned long size) {
    asio::buffer_copy(request_buffer.prepare(size), asio::buffer(bytes, size));
    request_buffer.commit(size);

    beast::error_code ec;

    while (request_buffer.size() > 0) {
        int bytes_used = request_parser.put(request_buffer.cdata(), ec);

        if (ec) {
            if (ec == http::error::need_more) response_buffer.consume(bytes_used);
            break;
        }
        request_buffer.consume(bytes_used);

        if (request_parser.is_done()) {
            auto message = request_parser.get();
            std::cout << "===== REQUEST =====" << std::endl ;
            std::cout << message.base().method_string() << " " << message.base().target() << std::endl;
            std::cout << message.body();
            break;
        }
    }
}

inline void process_ssl_read(unsigned char *bytes, unsigned long size) {
    asio::buffer_copy(response_buffer.prepare(size), asio::buffer(bytes, size));
    response_buffer.commit(size);

    beast::error_code ec;

    while (response_buffer.size() > 0) {
        int bytes_used = response_parser.put(response_buffer.cdata(), ec);

        if (ec) {
            if (ec == http::error::need_more) response_buffer.consume(bytes_used);
            break;
        }
        response_buffer.consume(bytes_used);


        if (response_parser.is_done()) {
            auto message = response_parser.get();

            std::cout << "===== RESPONSE =====" << std::endl ;
            std::cout << message.base().result() << std::endl;
            std::cout << message.body() << std::endl;
            break;
        }
    }
}