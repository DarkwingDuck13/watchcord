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

## Next Steps
1.  **Bot Logic Foundation:** Define the basic Discord Bot class and connection handler.
2.  **Transcription Engine:** Decide on or integrate the STT (Speech-to-Text) provider.
3.  **Watchcord UI/Input:** Map out how the "Hold-to-Talk" button will trigger the recording sequence.

## Current Status
- Repo Created: `watchcord`
- Architecture Mapped: Bot-based approach confirmed.
- Next Task: Starting with the core Bot logic.