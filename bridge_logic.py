import requests
from bot_handler import DiscordBotHandler

class WatchcordBridge:
    def __init__(self, bot_token, channel_id, speeches_url="http://speaches.tailca46f9.ts.net:8000"):
        self.bot = DiscordBotHandler(bot_token, channel_id)
        self.speeches_url = speeches_url

    def process_voice_input(self, audio_bytes):
        # 1. Send audio to the speeches server for transcription
        try:
            response = requests.post(self.speeches_url, data=audio_bytes)
            if response.status_code == 200:
                transcript = response.text.strip()
            else:
                # If it's a JSON response, we might need to parse it
                try:
                    transcript = response.json().get("text", "")
                except:
                    transcript = response.text.strip()
        except Exception as e:
            print(f"Error during transcription: {e}")
            return f"Error transcribing: {e}"

        # 2. Send the transcript to Discord via our bot handler
        if transcript:
            self.bot.send_message(transcript)
            return transcript
        else:
            return "No transcript received."

# Example usage (would be called by your watch/phone input):
# bridge = WatchcordBridge(bot_token='YOUR_TOKEN', channel_id=123456789)
# bridge.process_voice_input(raw_audio_bytes)