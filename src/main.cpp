#include <iostream>
#include <functional>

#include <argparse/argparse.hpp>
#include <asio.hpp>
#include <opencv2/opencv.hpp>

class printer {
private:
	asio::steady_timer timer;
	int count;
public:
	explicit printer(asio::io_context& io): timer(io, asio::chrono::seconds(1)), count(0) {
		timer.async_wait(std::bind(&printer::print, this));
	}

	void print(){
		if (count < 5) {
			std::cout << count << std::endl;
			++count;
			timer.expires_at(timer.expiry() + asio::chrono::seconds(1));
			timer.async_wait(std::bind(&printer::print, this));
		}
	}

	~printer() {
		std::cout << "The final value is " << count << std::endl;
	}
};

int main(int argc, char** argv) {
	asio::io_context io;
	printer printer_obj(io);
	io.run();
}