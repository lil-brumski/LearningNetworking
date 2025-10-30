#include <iostream>
#include <functional>
#include <thread>
#include <array>

#include <argparse/argparse.hpp>
#include <asio.hpp>
#include <opencv2/opencv.hpp>

class printer;
class printer {
private:
	asio::strand<asio::io_context::executor_type> strand_obj;
	asio::steady_timer timer_one;
	asio::steady_timer timer_two;
	int count;
public:
	explicit printer(asio::io_context& io): 
		strand_obj(asio::make_strand(io)),
		timer_one(io, asio::chrono::seconds(1)), 
		timer_two(io, asio::chrono::seconds(1)), 
		count(0) {

		timer_one.async_wait(asio::bind_executor(strand_obj, std::bind(&printer::print_one, this)));
		timer_two.async_wait(asio::bind_executor(strand_obj, std::bind(&printer::print_two, this)));
		/*timer_one.async_wait(std::bind(&printer::print_one, this));
		timer_two.async_wait(std::bind(&printer::print_two, this));*/
	}

	void print_one(){
		if (count < 10) {
			std::cout << "Timer 1: " << count << std::endl;
			++count;
			timer_one.expires_at(timer_one.expiry() + asio::chrono::seconds(1));
			timer_one.async_wait(asio::bind_executor(strand_obj, std::bind(&printer::print_one, this)));
			//timer_one.async_wait(std::bind(&printer::print_one, this));
		}
	}

	void print_two() {
		if (count < 10) {
			std::cout << "Timer 2: " << count << std::endl;
			++count;
			timer_one.expires_at(timer_one.expiry() + asio::chrono::seconds(1));
			timer_two.async_wait(asio::bind_executor(strand_obj, std::bind(&printer::print_two, this)));
			//timer_two.async_wait(std::bind(&printer::print_two, this));		
		}
	}

	~printer() {
		std::cout << "The final value is " << count << std::endl;
	}
};

void First() {
	asio::io_context io;
	printer printer_obj(io);

	std::thread thread_obj_one([&]()->void {
		io.run();
	});
	io.run();

	thread_obj_one.join();
}

int main(int argc, char** argv) {
	try {
		if (argc != 2) {
			std::cout << ":(" << std::endl;
			return 1;
		}
		asio::io_context io;
		asio::ip::tcp::resolver r_obj(io);
		asio::ip::tcp::resolver::results_type endpoints = r_obj.resolve(argv[1], "daytime");
		asio::ip::tcp::socket socket_var(io);
		asio::connect(socket_var, endpoints);

		while (true) {
			std::array<char, 128> data;
			std::error_code err;
			size_t length_var = socket_var.read_some(asio::buffer(data), err);

			if (err == asio::error::eof) {
				break;
			}
			else {
				throw std::system_error(err);
			}
		}
	}
	catch (const std::exception& error) {
		std::cerr << error.what() << std::endl;
	}
	
}