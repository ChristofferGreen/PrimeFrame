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
  Callback rootCb;
  rootCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerDown) {
      calls.push_back("root");
      return true;
    }
    return false;
  };
  childCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerDown) {
      calls.push_back("child");
    }
    return false;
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

TEST_CASE("hit test skips transparent nodes") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId button = makeNode(frame, 40.0f, 40.0f);
  NodeId overlay = makeNode(frame, 100.0f, 100.0f);
  frame.addChild(root, button);
  frame.addChild(root, overlay);

  Node* overlayNode = frame.getNode(overlay);
  overlayNode->hitTestVisible = false;

  bool called = false;
  Callback cb;
  cb.onEvent = [&](Event const&) {
    called = true;
    return true;
  };
  Node* buttonNode = frame.getNode(button);
  buttonNode->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event down;
  down.type = EventType::PointerDown;
  down.x = 2.0f;
  down.y = 2.0f;
  router.dispatch(down, frame, output, nullptr);

  CHECK(called);
}

TEST_CASE("capture and drag") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, child);

  std::vector<EventType> events;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerEnter || ev.type == EventType::PointerLeave) {
      return false;
    }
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

TEST_CASE("hover dispatch returns handled") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId node = makeNode(frame, 40.0f, 40.0f);
  frame.addChild(root, node);

  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    return ev.type == EventType::PointerEnter || ev.type == EventType::PointerLeave;
  };
  Node* nodePtr = frame.getNode(node);
  nodePtr->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event move;
  move.type = EventType::PointerMove;
  move.pointerId = 1;
  move.x = 2.0f;
  move.y = 2.0f;

  bool handled = router.dispatch(move, frame, output, nullptr);
  CHECK(handled);
}

TEST_CASE("pointer down focuses nearest focusable ancestor") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId container = makeNode(frame, 80.0f, 80.0f);
  NodeId focusable = makeNode(frame, 40.0f, 40.0f);
  Node* focusNode = frame.getNode(focusable);
  REQUIRE(focusNode != nullptr);
  focusNode->focusable = true;
  frame.addChild(root, container);
  frame.addChild(container, focusable);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  FocusManager focus;
  Event down;
  down.type = EventType::PointerDown;
  down.pointerId = 1;
  down.x = 10.0f;
  down.y = 10.0f;

  router.dispatch(down, frame, output, &focus);
  CHECK(focus.focusedNode() == focusable);
}

TEST_CASE("clearCapture resets hover target for pointer") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId node = makeNode(frame, 40.0f, 40.0f);
  frame.addChild(root, node);

  int enterCount = 0;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerEnter) {
      enterCount += 1;
      return true;
    }
    return false;
  };
  Node* nodePtr = frame.getNode(node);
  nodePtr->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event move;
  move.type = EventType::PointerMove;
  move.pointerId = 7;
  move.x = 2.0f;
  move.y = 2.0f;

  router.dispatch(move, frame, output, nullptr);
  CHECK(enterCount == 1);

  router.clearCapture(move.pointerId);

  router.dispatch(move, frame, output, nullptr);
  CHECK(enterCount == 2);
}

TEST_CASE("clearAllCaptures clears captured nodes") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId childA = makeNode(frame, 20.0f, 20.0f);
  NodeId childB = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, childA);
  frame.addChild(root, childB);
  Node* childAPtr = frame.getNode(childA);
  Node* childBPtr = frame.getNode(childB);
  REQUIRE(childAPtr != nullptr);
  REQUIRE(childBPtr != nullptr);
  childAPtr->localX = 0.0f;
  childAPtr->localY = 0.0f;
  childBPtr->localX = 50.0f;
  childBPtr->localY = 0.0f;

  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    return ev.type == EventType::PointerDown;
  };
  frame.getNode(childA)->callbacks = frame.addCallback(cb);
  frame.getNode(childB)->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;

  Event downA;
  downA.type = EventType::PointerDown;
  downA.pointerId = 1;
  downA.x = 1.0f;
  downA.y = 1.0f;
  router.dispatch(downA, frame, output, nullptr);

  Event downB = downA;
  downB.pointerId = 2;
  downB.x = 55.0f;
  downB.y = 5.0f;
  router.dispatch(downB, frame, output, nullptr);

  CHECK(router.capturedNode(1) == childA);
  CHECK(router.capturedNode(2) == childB);

  router.clearAllCaptures();

  CHECK(!router.capturedNode(1).isValid());
  CHECK(!router.capturedNode(2).isValid());
}

TEST_CASE("drag threshold delays pointer drag event") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, child);

  std::vector<EventType> events;
  Callback cb;
  cb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerEnter || ev.type == EventType::PointerLeave) {
      return false;
    }
    events.push_back(ev.type);
    return true;
  };
  frame.getNode(child)->callbacks = frame.addCallback(cb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  router.setDragThreshold(6.0f);

  Event down;
  down.type = EventType::PointerDown;
  down.pointerId = 3;
  down.x = 1.0f;
  down.y = 1.0f;
  router.dispatch(down, frame, output, nullptr);

  Event move;
  move.type = EventType::PointerMove;
  move.pointerId = 3;
  move.x = 4.0f;
  move.y = 4.0f;
  router.dispatch(move, frame, output, nullptr);

  Event drag = move;
  drag.x = 10.0f;
  drag.y = 10.0f;
  router.dispatch(drag, frame, output, nullptr);

  Event up = move;
  up.type = EventType::PointerUp;
  up.x = 10.0f;
  up.y = 10.0f;
  router.dispatch(up, frame, output, nullptr);

  REQUIRE(events.size() >= 4);
  CHECK(events[0] == EventType::PointerDown);
  CHECK(events[1] == EventType::PointerMove);
  CHECK(events[2] == EventType::PointerDrag);
  CHECK(events.back() == EventType::PointerUp);
}

TEST_CASE("hit test prefers higher local order when overlapping") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  NodeId back = makeNode(frame, 30.0f, 30.0f);
  NodeId front = makeNode(frame, 30.0f, 30.0f);
  frame.addChild(root, back);
  frame.addChild(root, front);

  bool backHit = false;
  bool frontHit = false;
  Callback backCb;
  backCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerDown) {
      backHit = true;
      return true;
    }
    return false;
  };
  Callback frontCb;
  frontCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerDown) {
      frontHit = true;
      return true;
    }
    return false;
  };
  frame.getNode(back)->callbacks = frame.addCallback(backCb);
  frame.getNode(front)->callbacks = frame.addCallback(frontCb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event down;
  down.type = EventType::PointerDown;
  down.x = 2.0f;
  down.y = 2.0f;
  router.dispatch(down, frame, output, nullptr);

  CHECK_FALSE(backHit);
  CHECK(frontHit);
}

TEST_CASE("scroll routes to topmost viewport") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  Node* rootNode = frame.getNode(root);
  rootNode->layout = LayoutType::None;

  NodeId back = makeNode(frame, 80.0f, 80.0f);
  NodeId front = makeNode(frame, 80.0f, 80.0f);
  Node* backNode = frame.getNode(back);
  Node* frontNode = frame.getNode(front);
  backNode->isViewport = true;
  frontNode->isViewport = true;
  frame.addChild(root, back);
  frame.addChild(root, front);

  bool backScroll = false;
  bool frontScroll = false;
  Callback backCb;
  backCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerScroll) {
      backScroll = true;
      return true;
    }
    return false;
  };
  Callback frontCb;
  frontCb.onEvent = [&](Event const& ev) {
    if (ev.type == EventType::PointerScroll) {
      frontScroll = true;
      return true;
    }
    return false;
  };
  backNode->callbacks = frame.addCallback(backCb);
  frontNode->callbacks = frame.addCallback(frontCb);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event scroll;
  scroll.type = EventType::PointerScroll;
  scroll.x = 4.0f;
  scroll.y = 4.0f;
  scroll.scrollY = 12.0f;
  router.dispatch(scroll, frame, output, nullptr);

  CHECK_FALSE(backScroll);
  CHECK(frontScroll);
}

TEST_CASE("event diagnostics track hit-test cost") {
  Frame frame;
  NodeId root = makeRoot(frame, 100.0f, 100.0f);
  NodeId child = makeNode(frame, 20.0f, 20.0f);
  frame.addChild(root, child);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event scroll;
  scroll.type = EventType::PointerScroll;
  scroll.x = 2.0f;
  scroll.y = 2.0f;
  scroll.scrollY = 1.0f;
  router.dispatch(scroll, frame, output, nullptr);

  EventDiagnostics diagnostics = router.diagnostics();
  CHECK(diagnostics.hitTestQueries == 2);
  CHECK(diagnostics.hitTestCost >= diagnostics.lastHitTestCost);
  CHECK(diagnostics.lastHitTestCost > 0);
  CHECK(diagnostics.averageHitTestCost() >= 1.0);

  router.resetDiagnostics();
  diagnostics = router.diagnostics();
  CHECK(diagnostics.hitTestQueries == 0);
  CHECK(diagnostics.hitTestCost == 0);
  CHECK(diagnostics.lastHitTestCost == 0);
}

TEST_CASE("hit test uses rounded node endpoints") {
  Frame frame;
  NodeId root = makeRoot(frame, 20.0f, 20.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);
  rootNode->hitTestVisible = false;

  NodeId child = makeNode(frame, 1.0f, 1.0f);
  Node* childNode = frame.getNode(child);
  REQUIRE(childNode != nullptr);
  childNode->localX = 0.51f;
  childNode->localY = 0.51f;

  bool called = false;
  Callback cb;
  cb.onEvent = [&](Event const& event) {
    called = event.type == EventType::PointerDown;
    return called;
  };
  childNode->callbacks = frame.addCallback(cb);
  frame.addChild(root, child);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event down;
  down.type = EventType::PointerDown;
  down.x = 0.75f;
  down.y = 0.75f;
  CHECK_FALSE(router.dispatch(down, frame, output, nullptr));
  CHECK_FALSE(called);

  down.x = 1.1f;
  down.y = 1.1f;
  CHECK(router.dispatch(down, frame, output, nullptr));
  CHECK(called);
}

TEST_CASE("hit test uses rounded clip endpoints") {
  Frame frame;
  NodeId root = makeRoot(frame, 1.0f, 1.0f);
  Node* rootNode = frame.getNode(root);
  REQUIRE(rootNode != nullptr);
  rootNode->localX = 0.51f;
  rootNode->localY = 0.51f;
  rootNode->clipChildren = true;
  rootNode->hitTestVisible = false;

  NodeId child = makeNode(frame, 5.0f, 5.0f);
  Node* childNode = frame.getNode(child);
  REQUIRE(childNode != nullptr);
  childNode->localX = -0.4f;
  childNode->localY = -0.4f;

  int hitCount = 0;
  Callback cb;
  cb.onEvent = [&](Event const& event) {
    if (event.type == EventType::PointerDown) {
      hitCount++;
      return true;
    }
    return false;
  };
  childNode->callbacks = frame.addCallback(cb);
  frame.addChild(root, child);

  LayoutEngine engine;
  LayoutOutput output;
  engine.layout(frame, output);

  EventRouter router;
  Event down;
  down.type = EventType::PointerDown;
  down.x = 0.9f;
  down.y = 0.9f;
  CHECK_FALSE(router.dispatch(down, frame, output, nullptr));
  CHECK(hitCount == 0);

  down.x = 1.1f;
  down.y = 1.1f;
  CHECK(router.dispatch(down, frame, output, nullptr));
  CHECK(hitCount == 1);
}

TEST_SUITE_END();
