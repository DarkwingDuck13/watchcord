# Watchcord Project Plan

## Overview
Watchcord is a Discord bridge designed for Asteroid OS. It allows users to convert hold-to-talk voice input from an external device (like the watch) into transcribed messages in a specific Discord channel.

## Goals
- **Voice $\rightarrow$ Discord:** A seamless pipeline where spoken words become text on Discord.
- **Hold-to-Talk Mechanic:** Natural, intuitive interaction for the user.
- **Specific Targeting:** Unlike general bots that might spam, Watchcord focuses on one specific channel in a dedicated server.
- **Scrolling Buffer:** The channel's output isn't spoken back; it provides a legible scrolling buffer of the channel history on the watch screen.

## Architecture Choice
- **Discord Bot Approach:** We are using a proper Discord Bot (rather than a User Token) to keep the connection clean and independent.
- **Pipeline:** UI / Input $\rightarrow$ Voice Recording $\rightarrow$ Transcription $\rightarrow$ Discord Bot Logic.

## Friday's Observations & Reasoning
*Based on Asteroid-Friday bridge analysis:*

1.  **Packet Handling:** Following the `BridgeService` pattern, we should use a tag-based system (like "VOIC") to handle different types of data streams efficiently over Bluetooth/RFCOMM.
2.  **State Management:** Like the Friday Bridge, Watchcord needs a clear way to handle "listening" states and "processing" states without blocking the main UI thread.
3.  **Data Flow:** We can mimic the `FridayApiClient` logic where raw data (WAV) is fed into a processing engine that returns both a transcript and a response object.

## Current Status
- **Phase 1: Complete.** Green build achieved with fake data. QML layout is set, CMakeLists is cleaned, and basic directory structure is ready.
- **Phase 2: Complete.** Python logic for `bot_handler.py` (async) and `bridge_logic.py` (STT + Bot integration) is implemented.

## Phase 3: The Relay Service (Planning & Basics)
*Goal: Create a small web service to act as the middleman.*

**Core Requirements:**
- **POST /voice:** Accepts raw audio bytes $\rightarrow$ sends to STT engine $\rightarrow$ gets transcript $\rightarrow$ sends to Discord via `bot_handler`.
- **GET /feed:** Returns the last $N$ messages from the specific Discord channel for the scrolling buffer.
- **State:** The relay holds the Discord Token so the watch/phone doesn't have to.

## Phase 4: Watch talks to the relay
- QML polls GET /feed with XMLHttpRequest and a Timer
- Reuse asteroid-friday's recorder for voice
