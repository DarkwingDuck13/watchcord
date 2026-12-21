# Relay Service Plan (Phase 3)

## Tech Stack
- **Language:** Python
- **Framework:** FastAPI (for its easy async support and JSON handling)

## Endpoints
### POST /voice
- **Input:** Raw audio bytes (from watch)
- **Process:** 
    1. Receive audio.
    2. Send to STT engine (`speeches_url`).
    3. Parse the "text" field from the response.
    4. Call `bot_handler.send_message(transcript)`.
- **Output:** JSON object with `{ "status": "success", "transcript": "..." }`

### GET /feed
- **Input:** None (or optional `count`)
- **Process:** 
    1. Fetch the last $N$ messages from the designated Discord channel.
    2. Format as a list of strings.
- **Output:** JSON array: `["Message 1", "Message 2", ...]`

## Key Design Choices
- **Token Storage:** The Discord Token lives here, not on the watch.
- **Async Flow:** Everything will be `async` to handle multiple messages/requests without blocking.
- **Simplicity First:** No complex "multitasking" yet—just getting these two endpoints solid first.