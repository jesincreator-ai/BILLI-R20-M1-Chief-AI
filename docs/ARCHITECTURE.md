# Chief AI — architecture notes

Routes bounded local requests between registered managers. No LLM or cloud inference is assumed; orchestration is deterministic and resource-bounded.

The manager is a local C++ component. It exchanges bounded messages using protocol v1 and must not block the main event loop. Any ESP-IDF peripheral driver belongs in a separate adapter and must have a mock counterpart for host tests. Do not allocate unbounded memory or perform network calls in the manager core.
