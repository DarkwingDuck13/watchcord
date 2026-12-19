import discord
from discord.ext import commands
import json
import os

class WatchcordBot(commands.Bot):
    def __init__(self):
        # Load configuration from a JSON file to keep the token out of the public repo
        with open('config.json', 'r') as f:
            self.config = json.load(f)
        
        # Check for environment variable first, then fall back to config.json
        token = os.getenv("WATCHCORD_TOKEN") or self.config.get("token")
        
        # Initialize the bot with the secret token
        intents = discord.Intents.default()
        intents.message_content = True
        super().__init__(command_prefix="!", intents=intents, hidden_emoji=None, token=token)

    async def on_ready(self):
        print(f"Logged in as {self.user} (ID: {self.user})")
        # A simple "Hello World" message to confirm the connection works
        channel = self.get_channel(self.config.get("channel_id"))
        if channel:
            await channel.send("Hello, Watchcord! The heart is beating.")
        else:
            print("No channel_id specified in config.json yet!")

    async def send_transcript(self, text):
        # Placeholder for the transcription logic we'll build next
        channel = self.get_channel(self.config.get("channel_id"))
        if channel:
            await channel.send(text)

# To run the bot (for testing purposes)
# if __name__ == "__main__":
#     bot = WatchcordBot()
#     bot.run()
