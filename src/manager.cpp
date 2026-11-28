#include "billi/manager/manager.hpp"
namespace billi::chief {
protocol::ManagerId Manager::id() const noexcept { return protocol::ManagerId::Chief; }
const char* Manager::capability() const noexcept { return "Local request coordination and deterministic manager routing"; }
void Manager::tick(std::uint32_t now_ms) noexcept { last_tick_ms_=now_ms; }
protocol::Status Manager::handle(const protocol::Message& request, protocol::Message& response) noexcept {
  if (!protocol::valid_message(request) || request.header.destination!=id()) return protocol::Status::Invalid;
  if (request.header.priority==protocol::Priority::Emergency && id()!=protocol::ManagerId::Guardian) return protocol::Status::Rejected;
  response=request;
  response.header.source=id();
  response.header.destination=request.header.source;
  response.header.type=protocol::MessageType::Response;
  if (id()==protocol::ManagerId::Controller) return protocol::Status::Rejected; // fail-closed until verified hardware + Guardian adapter exist
  if (id()==protocol::ManagerId::Vision || id()==protocol::ManagerId::Navigation) return protocol::Status::Unsupported; // simulation boundary only
  return protocol::Status::Ok;
}
}
