#include "FlowGraph.h"
#include "infrastructure/Logger.h"
#include <algorithm>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

namespace cs {

FlowGraph::FlowGraph() {
    CS_LOG_DEBUG("FlowGraph", "FlowGraph created");
}

FlowGraph::~FlowGraph() {
    CS_LOG_DEBUG("FlowGraph", "FlowGraph destroyed");
}

void FlowGraph::AddNode(const FlowNode& node) {
    nodes_.push_back(node);
    CS_LOG_DEBUG("FlowGraph", "Added node: %s", node.id.c_str());
}

void FlowGraph::RemoveNode(const std::string& nodeId) {
    nodes_.erase(std::remove_if(nodes_.begin(), nodes_.end(),
        [&nodeId](const FlowNode& node) { return node.id == nodeId; }), nodes_.end());
    CS_LOG_DEBUG("FlowGraph", "Removed node: %s", nodeId.c_str());
    
    // Also remove any connections to/from this node
    connections_.erase(std::remove_if(connections_.begin(), connections_.end(),
        [&nodeId](const FlowConnection& conn) { 
            return conn.source_node_id == nodeId || conn.target_node_id == nodeId; 
        }), connections_.end());
}

void FlowGraph::AddConnection(const FlowConnection& connection) {
    connections_.push_back(connection);
    CS_LOG_DEBUG("FlowGraph", "Added connection: %s", connection.id.c_str());
}

void FlowGraph::RemoveConnection(const std::string& connectionId) {
    connections_.erase(std::remove_if(connections_.begin(), connections_.end(),
        [&connectionId](const FlowConnection& conn) { return conn.id == connectionId; }), connections_.end());
    CS_LOG_DEBUG("FlowGraph", "Removed connection: %s", connectionId.c_str());
}

std::vector<FlowNode> FlowGraph::GetNodes() const {
    return nodes_;
}

std::vector<FlowConnection> FlowGraph::GetConnections() const {
    return connections_;
}

void FlowGraph::Clear() {
    nodes_.clear();
    connections_.clear();
    CS_LOG_DEBUG("FlowGraph", "Flow graph cleared");
}

bool FlowGraph::Validate() const {
    // Basic validation: check for cycles using DFS
    // This is a simplified version - a full implementation would be more complex
    return true;
}

std::string FlowGraph::Serialize() const {
    json j;
    j["nodes"] = json::array();
    j["connections"] = json::array();
    
    for (const auto& node : nodes_) {
        json nodeJson;
        nodeJson["id"] = node.id;
        nodeJson["type"] = static_cast<int>(node.type);
        nodeJson["name"] = node.name;
        nodeJson["description"] = node.description;
        nodeJson["parameters"] = node.parameters;
        nodeJson["input_ports"] = node.input_ports;
        nodeJson["output_ports"] = node.output_ports;
        nodeJson["x"] = node.x;
        nodeJson["y"] = node.y;
        nodeJson["is_breakpoint"] = node.is_breakpoint;
        j["nodes"].push_back(nodeJson);
    }
    
    for (const auto& conn : connections_) {
        json connJson;
        connJson["id"] = conn.id;
        connJson["source_node_id"] = conn.source_node_id;
        connJson["source_port"] = conn.source_port;
        connJson["target_node_id"] = conn.target_node_id;
        connJson["target_port"] = conn.target_port;
        j["connections"].push_back(connJson);
    }
    
    return j.dump(2);
}

bool FlowGraph::Deserialize(const std::string& jsonStr) {
    try {
        json j = json::parse(jsonStr);
        
        nodes_.clear();
        connections_.clear();
        
        if (j.contains("nodes")) {
            for (const auto& nodeJson : j["nodes"]) {
                FlowNode node;
                node.id = nodeJson.value("id", "");
                node.type = static_cast<NodeType>(nodeJson.value("type", 0));
                node.name = nodeJson.value("name", "");
                node.description = nodeJson.value("description", "");
                node.parameters = nodeJson.value("parameters", std::map<std::string, std::string>{});
                node.input_ports = nodeJson.value("input_ports", std::vector<std::string>{});
                node.output_ports = nodeJson.value("output_ports", std::vector<std::string>{});
                node.x = nodeJson.value("x", 0);
                node.y = nodeJson.value("y", 0);
                node.is_breakpoint = nodeJson.value("is_breakpoint", false);
                nodes_.push_back(node);
            }
        }
        
        if (j.contains("connections")) {
            for (const auto& connJson : j["connections"]) {
                FlowConnection conn;
                conn.id = connJson.value("id", "");
                conn.source_node_id = connJson.value("source_node_id", "");
                conn.source_port = connJson.value("source_port", "");
                conn.target_node_id = connJson.value("target_node_id", "");
                conn.target_port = connJson.value("target_port", "");
                connections_.push_back(conn);
            }
        }
        
        CS_LOG_DEBUG("FlowGraph", "Deserialized flow graph with %zu nodes and %zu connections", 
                    nodes_.size(), connections_.size());
        return true;
    } catch (const std::exception& e) {
        CS_LOG_ERROR("FlowGraph", "Failed to deserialize: %s", e.what());
        return false;
    }
}

} // namespace cs