#include "PrimeFrame/Frame.h"

#include <algorithm>

namespace PrimeFrame {

namespace {

void applyNodeDirty(Node& node, DirtyFlags flags) {
  node.dirtyFlags |= flags;
}

void clearNodeDirtyFlags(Node& node, DirtyFlags flags) {
  node.dirtyFlags &= ~flags;
}

void applyPrimitiveDirty(Primitive& primitive, DirtyFlags flags) {
  primitive.dirtyFlags |= flags;
}

void clearPrimitiveDirtyFlags(Primitive& primitive, DirtyFlags flags) {
  primitive.dirtyFlags &= ~flags;
}

} // namespace

Frame::Frame() {
  Theme defaultTheme;
  defaultTheme.name = "Default";
  defaultTheme.palette.push_back(Color{0.0f, 0.0f, 0.0f, 1.0f});
  defaultTheme.rectStyles.push_back(RectStyle{0, 1.0f});
  defaultTheme.textStyles.push_back(TextStyle{});
  themes_.push_back(defaultTheme);
  callbacks_.push_back(Callback{});
}

NodeId Frame::allocateNode() {
  if (!freeList_.empty()) {
    uint32_t index = freeList_.back();
    freeList_.pop_back();
    NodeSlot& slot = nodes_[index];
    slot.alive = true;
    slot.generation++;
    slot.node = Node{};
    slot.node.id = NodeId{index, slot.generation};
    return slot.node.id;
  }

  NodeSlot slot;
  slot.alive = true;
  slot.generation = 1;
  slot.node.id = NodeId{static_cast<uint32_t>(nodes_.size()), slot.generation};
  nodes_.push_back(slot);
  return slot.node.id;
}

bool Frame::isAlive(NodeId id) const {
  if (!id.isValid() || id.index >= nodes_.size()) {
    return false;
  }
  NodeSlot const& slot = nodes_[id.index];
  return slot.alive && slot.generation == id.generation;
}

NodeId Frame::createNode() {
  return allocateNode();
}

bool Frame::destroyNode(NodeId id) {
  if (!isAlive(id)) {
    return false;
  }

  NodeSlot& slot = nodes_[id.index];
  Node& node = slot.node;

  if (node.parent.isValid()) {
    removeChild(node.parent, id);
  }

  for (NodeId child : node.children) {
    if (isAlive(child)) {
      NodeSlot& childSlot = nodes_[child.index];
      childSlot.node.parent = NodeId{};
      applyNodeDirty(childSlot.node, DirtyFlags::All);
    }
  }

  removeRoot(id);
  node.children.clear();
  node.primitives.clear();
  slot.alive = false;
  freeList_.push_back(id.index);
  return true;
}

Node* Frame::getNode(NodeId id) {
  if (!isAlive(id)) {
    return nullptr;
  }
  return &nodes_[id.index].node;
}

Node const* Frame::getNode(NodeId id) const {
  if (!isAlive(id)) {
    return nullptr;
  }
  return &nodes_[id.index].node;
}

bool Frame::addChild(NodeId parent, NodeId child) {
  if (!isAlive(parent) || !isAlive(child) || parent == child) {
    return false;
  }

  Node& parentNode = nodes_[parent.index].node;
  Node& childNode = nodes_[child.index].node;

  NodeId cursor = parent;
  while (cursor.isValid()) {
    if (cursor == child) {
      return false;
    }
    Node const* cursorNode = static_cast<Frame const&>(*this).getNode(cursor);
    if (!cursorNode) {
      break;
    }
    cursor = cursorNode->parent;
  }

  if (childNode.parent == parent) {
    return true;
  }

  if (childNode.parent.isValid()) {
    removeChild(childNode.parent, child);
  }

  parentNode.children.push_back(child);
  childNode.parent = parent;
  removeRoot(child);
  applyNodeDirty(parentNode, DirtyFlags::All);
  applyNodeDirty(childNode, DirtyFlags::All);
  return true;
}

bool Frame::removeChild(NodeId parent, NodeId child) {
  if (!isAlive(parent) || !isAlive(child)) {
    return false;
  }

  Node& parentNode = nodes_[parent.index].node;
  auto it = std::remove(parentNode.children.begin(), parentNode.children.end(), child);
  if (it == parentNode.children.end()) {
    return false;
  }
  parentNode.children.erase(it, parentNode.children.end());

  Node& childNode = nodes_[child.index].node;
  if (childNode.parent == parent) {
    childNode.parent = NodeId{};
  }
  applyNodeDirty(parentNode, DirtyFlags::All);
  applyNodeDirty(childNode, DirtyFlags::All);
  return true;
}

bool Frame::setParent(NodeId child, NodeId parent) {
  if (!isAlive(child)) {
    return false;
  }
  if (!parent.isValid()) {
    Node& childNode = nodes_[child.index].node;
    if (childNode.parent.isValid()) {
      removeChild(childNode.parent, child);
    }
    addRoot(child);
    return true;
  }
  return addChild(parent, child);
}

void Frame::addRoot(NodeId node) {
  if (!isAlive(node)) {
    return;
  }
  Node& nodeRef = nodes_[node.index].node;
  if (nodeRef.parent.isValid()) {
    removeChild(nodeRef.parent, node);
  }
  removeRoot(node);
  nodeRef.parent = NodeId{};
  roots_.push_back(node);
  applyNodeDirty(nodeRef, DirtyFlags::All);
}

bool Frame::removeRoot(NodeId node) {
  auto it = std::remove(roots_.begin(), roots_.end(), node);
  if (it == roots_.end()) {
    return false;
  }
  roots_.erase(it, roots_.end());
  if (isAlive(node)) {
    applyNodeDirty(nodes_[node.index].node, DirtyFlags::All);
  }
  return true;
}

bool Frame::moveRootToFront(NodeId node) {
  if (!isAlive(node)) {
    return false;
  }
  auto it = std::find(roots_.begin(), roots_.end(), node);
  if (it == roots_.end()) {
    return false;
  }
  NodeId value = *it;
  roots_.erase(it);
  roots_.push_back(value);
  applyNodeDirty(nodes_[node.index].node, DirtyFlags::All);
  return true;
}

PrimitiveId Frame::addPrimitive(Primitive primitive) {
  applyPrimitiveDirty(primitive, DirtyFlags::All);
  primitives_.push_back(std::move(primitive));
  return static_cast<PrimitiveId>(primitives_.size() - 1);
}

Primitive* Frame::getPrimitive(PrimitiveId id) {
  if (id >= primitives_.size()) {
    return nullptr;
  }
  return &primitives_[id];
}

Primitive const* Frame::getPrimitive(PrimitiveId id) const {
  if (id >= primitives_.size()) {
    return nullptr;
  }
  return &primitives_[id];
}

void Frame::markPrimitiveDirty(PrimitiveId id, DirtyFlags flags) {
  if (id >= primitives_.size()) {
    return;
  }
  applyPrimitiveDirty(primitives_[id], flags);
}

void Frame::clearPrimitiveDirty(PrimitiveId id, DirtyFlags flags) {
  if (id >= primitives_.size()) {
    return;
  }
  clearPrimitiveDirtyFlags(primitives_[id], flags);
}

DirtyFlags Frame::primitiveDirtyFlags(PrimitiveId id) const {
  if (id >= primitives_.size()) {
    return DirtyFlags::None;
  }
  return primitives_[id].dirtyFlags;
}

CallbackId Frame::addCallback(Callback callback) {
  callbacks_.push_back(std::move(callback));
  return static_cast<CallbackId>(callbacks_.size() - 1);
}

Callback* Frame::getCallback(CallbackId id) {
  if (id == InvalidCallbackId || id >= callbacks_.size()) {
    return nullptr;
  }
  return &callbacks_[id];
}

Callback const* Frame::getCallback(CallbackId id) const {
  if (id == InvalidCallbackId || id >= callbacks_.size()) {
    return nullptr;
  }
  return &callbacks_[id];
}

ThemeId Frame::addTheme(Theme theme) {
  themes_.push_back(std::move(theme));
  return static_cast<ThemeId>(themes_.size() - 1);
}

Theme* Frame::getTheme(ThemeId id) {
  if (id >= themes_.size()) {
    return nullptr;
  }
  return &themes_[id];
}

Theme const* Frame::getTheme(ThemeId id) const {
  if (id >= themes_.size()) {
    return nullptr;
  }
  return &themes_[id];
}

void Frame::markNodeDirty(NodeId id, DirtyFlags flags) {
  if (!isAlive(id)) {
    return;
  }
  applyNodeDirty(nodes_[id.index].node, flags);
}

void Frame::clearNodeDirty(NodeId id, DirtyFlags flags) {
  if (!isAlive(id)) {
    return;
  }
  clearNodeDirtyFlags(nodes_[id.index].node, flags);
}

DirtyFlags Frame::nodeDirtyFlags(NodeId id) const {
  if (!isAlive(id)) {
    return DirtyFlags::None;
  }
  return nodes_[id.index].node.dirtyFlags;
}

} // namespace PrimeFrame
