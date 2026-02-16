#include "PrimeFrame/Events.h"
#include "PrimeFrame/Layout.h"

#include "third_party/doctest.h"

#include "test_helpers.hpp"

#include <string>
#include <vector>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;

TEST_SUITE_BEGIN("primeframe.events");

TEST_CASE("bubble order") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, child);

  std::vector<std::string> calls;

  Callback childCb;
  childCb.onEvent = [&](Event const&) {
    calls.push_back("child");
    return false;
  };
  Callback rootCb;
  rootCb.onEvent = [&](Event const&) {
    calls.push_back("root");
    return true;
  };

  Node* childNode = frame.getNode(child);
  Node* rootNode = frame.getNode(root);
  childNode->callbacks = frame.addCallback(childCb);
  rootNode->callbacks = frame.addCallback(rootCb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event evt;
  evt.type = EventType::PointerDown;
  evt.x = 1.0f;
  evt.y = 1.0f;
  router.dispatch(evt, frame, output, nullptr);

  CHECK(calls.size() == 2);
  CHECK(calls[0] == "child");
  CHECK(calls[1] == "root");
}

TEST_CASE("capture and drag") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, child);

  std::vector<EventType> events;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    events.push_back(ev.type);
    return true;
  };
  Node* childNode = frame.getNode(child);
  childNode->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event down;
  down.type = EventType::PointerDown;
  down.pointerId = 1;
  down.x = 2.0f;
  down.y = 2.0f;
  router.dispatch(down, frame, output, nullptr);

  Event move;
  move.type = EventType::PointerMove;
  move.pointerId = 1;
  move.x = 20.0f;
  move.y = 20.0f;
  router.dispatch(move, frame, output, nullptr);

  Event up;
  up.type = EventType::PointerUp;
  up.pointerId = 1;
  up.x = 20.0f;
  up.y = 20.0f;
  router.dispatch(up, frame, output, nullptr);

  REQUIRE(events.size() >= 2);
  CHECK(events[0] == EventType::PointerDown);
  CHECK(events[1] == EventType::PointerDrag);
}

TEST_CASE("scroll to viewport") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId viewport = makeNode(frame, 50.0f, 50.0f);
  Node* viewportNode = frame.getNode(viewport);
  viewportNode->isViewport = true;
  frame.addChild(root, viewport);

  bool called = false;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    called = ev.type == EventType::PointerScroll;
    return true;
  };
  viewportNode->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event scroll;
  scroll.type = EventType::PointerScroll;
  scroll.x = 1.0f;
  scroll.y = 1.0f;
  scroll.scrollY = 10.0f;

  router.dispatch(scroll, frame, output, nullptr);
  CHECK(called);
}

TEST_CASE("keyboard to focus") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId focusNode = makeNode(frame, 20.0f, 20.0f);
  Node* focusNodePtr = frame.getNode(focusNode);
  focusNodePtr->focusable = true;
  frame.addChild(root, focusNode);

  bool called = false;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    called = ev.type == EventType::KeyDown;
    return true;
  };
  focusNodePtr->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  FocusManager focus;
  focus.setActiveRoot(frame, output, root);
  focus.setFocus(frame, output, focusNode);

  EventRouter router;
  Event key;
  key.type = EventType::KeyDown;
  key.key = 32;
  router.dispatch(key, frame, output, &focus);

  CHECK(called);
}

TEST_SUITE_END();
