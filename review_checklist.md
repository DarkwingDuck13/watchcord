# Review checklist (from Claude). Work top to bottom. Don't start a phase until the one before it is done.

## Phase 1: Green build with fake data (do this first)
- [ ] Copy asteroid-friday's project skeleton and CI workflow (CMakeLists, desktop file, qrc, main.cpp) and rename for watchcord
- [ ] main.qml: use the Application root from org.asteroid.controls (see knowledge base: qml_patterns, visual_design_guide)
- [ ] Screen is round, about 400x400: no hard-coded sizes, keep text off the curved edges
- [ ] Use a ListModel with five fake messages; auto-scroll to newest; clip: true
- [ ] One commit with commit_files, then check the build. Report when green.

## Phase 2: Fix the Python (not built by CI, so review carefully)
- [ ] bot_handler.py: remove the invalid keyword in Bot(); add intents; make send_message and handle_voic_tag async; wait_until_ready before get_channel
- [ ] bridge_logic.py: STT must POST multipart to /v1/audio/transcriptions (copy asteroid-friday's exact request); parse the JSON "text" field; return clear errors with status codes; add a timeout; no bare except; await the Discord send

## Phase 3: Plan, then build the relay
- [ ] Write a short plan in PROJECT_PLAN.md: a small web service with POST /voice (audio in, transcript posted to Discord) and GET /feed (recent channel messages for the watch). The Discord token lives only on the relay.

## Phase 4: Watch talks to the relay
- [ ] QML polls GET /feed with XMLHttpRequest and a Timer
- [ ] Reuse asteroid-friday's recorder for voice
