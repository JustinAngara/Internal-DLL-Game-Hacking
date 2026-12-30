#pragma once
#include <string>
#include <cstdint>
#include "../ext/http/httplib.h"
class Network
{
public:
	using Handler = httplib::Server::Handler;
	enum class Method { Get, Post, Put, Delete };
public:
	Network(std::string ipAddr = "127.0.0.1", uint16_t port = 54000)
		: m_ipAddr(ipAddr), m_port(port) { }

	~Network() { StopServer(); }

	Network(const Network&)            = delete;
	Network& operator=(const Network&) = delete;
public:
	void AddEndpoint(const std::string& path, Handler handler, Method method = Method::Get);
	void StartServer();
	void StopServer();

private:
	std::string     m_ipAddr{};
	uint16_t        m_port{};
	httplib::Server m_server{};
	std::thread     m_thread{};
};
