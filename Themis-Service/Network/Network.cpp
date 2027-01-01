#include "Network.h"


void Network::addEndpoint(const std::string& path, Handler handler, Method method)
{
    switch (method)
    {
        case Method::Get:    m_server.Get(path, std::move(handler));    break;
        case Method::Post:   m_server.Post(path, std::move(handler));   break;
        case Method::Put:    m_server.Put(path, std::move(handler));    break;
        case Method::Delete: m_server.Delete(path, std::move(handler)); break;
    }
}

bool Network::startServer()
{
    // require each network to have an associated health
    addEndpoint("/health", [](const httplib::Request&, httplib::Response& res) {
        res.set_content(R"({"status":"ok"})", "application/json");
    });

    addEndpoint("/payload", [](const httplib::Request& req, httplib::Response& res) {
        std::cout << "------------------------\n";
        std::cout << req.body << "\n";
        std::cout << "------------------------\n";
        res.set_content(R"({"status":"ok"})", "application/json");
    }, Method::Post);

    // multithread
    m_thread = std::thread([this]() {
        m_server.listen(m_ipAddr, m_port);
    });
    return true;
}

bool Network::stopServer()
{
    m_server.stop();

    if (m_thread.joinable())
    {
        m_thread.join();
    }
    return true;
}