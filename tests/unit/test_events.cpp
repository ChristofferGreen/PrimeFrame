#include "PrimeFrame/Events.h"
#include "PrimeFrame/Layout.h"
#include "test_harness.hpp"
#include "test_helpers.hpp"

#include <string>
#include <vector>

using namespace PrimeFrame;
using PrimeFrameTestHelpers::makeNode;
using PrimeFrameTestHelpers::makeRoot;

PM_TEST(Events, BubbleOrder) {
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

  PM_CHECK(calls.size() == 2, "bubble count");
  PM_CHECK(calls[0] == "child", "child first");
  PM_CHECK(calls[1] == "root", "root second");
}

PM_TEST(Events, CaptureAndDrag) {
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

  PM_CHECK(events.size() >= 2, "events recorded");
  PM_CHECK(events[0] == EventType::PointerDown, "down first");
  PM_CHECK(events[1] == EventType::PointerDrag, "drag after threshold");
}

PM_TEST(Events, ScrollToViewport) {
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
  PM_CHECK(called, "viewport scroll handled");
}

PM_TEST(Events, KeyboardToFocus) {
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

  PM_CHECK(called, "keyboard delivered to focus");
}
