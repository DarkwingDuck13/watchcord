import requests
import asyncio
from bot_handler import DiscordBotHandler

class WatchcordBridge:
    def __init__(self, bot_token, channel_id, speeches_url="http://speaches.tailca46f9.ts.net:8000"):
        self.bot = DiscordBotHandler(bot_token, channel_id)
        self.speeches_url = speeches_url

    async def process_voice_input(self, audio_bytes):
        # Claude requested a multipart POST to /v1/audio/transcriptions
        try:
            files = {'audio': (None, audio_bytes)}
            response = requests.post(f"{self.speeches_url}/v1/audio/transcriptions", files=files)
            
            if response.status_code == 200:
                # Parse the JSON "text" field
                try:
                    transcript = response.json().get("text", "")
                except:
                    transcript = response.text.strip()
            else:
                return f"Error: Server returned status {response.status_code}"
        except Exception as e:
            return f"Error during transcription: {e}"

        # Send the transcript to Discord via our bot handler (now awaited!)
        if transcript:
            await self.bot.send_message(transcript)
            return transcript
        else:
            return "No transcript received."

# Example usage:
# async def main():
#     bridge = WatchcordBridge(bot_token='YOUR_TOKEN', channel_id=123456789)
#     result = await bridge.process_voice_input(raw_audio_bytes)
#     print(result)
# asyncio.run(main())