#include "Network.h"
std::vector<uint8_t> ClientNetwork::serialize(const C2S::STDPayload& p)
{
    std::vector<uint8_t> out;
    out.reserve(sizeof(p.hash) + p.body.size());

    for (int i = 0; i < 8; ++i)
    {
        out.push_back(static_cast<uint8_t>((p.hash >> (i * 8)) & 0xFF));
    }

    out.insert(out.end(), p.body.begin(), p.body.end());
    return out;
}


bool ClientNetwork::sendPayload(const C2S::STDPayload& payload, const std::string& route)
{
    httplib::Client client(m_ipAddr, m_port);

    const std::vector<uint8_t> buffer = serialize(payload);

    const char* data = reinterpret_cast<const char*>(buffer.data());

    const httplib::Result res = client.Post(route, data, buffer.size(), "application/octet-stream");

    return res && res->status == 200;
}