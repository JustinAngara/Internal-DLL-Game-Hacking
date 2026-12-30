#include "Network.h"


void Network::AddEndpoint(const std::string& path, Handler handler, Method method)
{
    switch (method)
    {
    case Method::Get:    m_server.Get(path, std::move(handler));    break;
    case Method::Post:   m_server.Post(path, std::move(handler));   break;
    case Method::Put:    m_server.Put(path, std::move(handler));    break;
    case Method::Delete: m_server.Delete(path, std::move(handler)); break;
    }
}

void Network::StartServer()
{
    m_server.Get("/", [](const httplib::Request&, httplib::Response& res) {
        res.set_content("Themis online", "text/plain");
    });

    m_server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status":"ok"})", "application/json");
    });

    m_thread = std::thread([this]() 
    {
        m_server.listen(m_ipAddr, m_port);
    });
}

void Network::StopServer()
{
    m_server.stop();

    if (m_thread.joinable())
    {
        m_thread.join();
    }
}