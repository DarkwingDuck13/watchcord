# Friday's Research: Round Watch UI Best Practices

## Key Takeaways for Watchcord:
1. **Arc Text:** Instead of flat blocks, try to let the text follow the curve of the circle at the top and bottom. This prevents the corners from feeling "wasted."
2. **Steady Scrolling:** When moving between messages, ensure the scroll position stays anchored. Sudden jumps are disorienting on a small screen.
3. **Virtualization:** Only render what's visible! Even for 5-10 messages, it keeps the UI snappy and light.
4. **Visual Feedback:** Use "skeleton" screens or pulsing indicators while waiting for the Discord transcript to arrive so the watch doesn't feel like it's "thinking."

## Design Goals:
- Keep text away from the extreme curved edges.
- Focus on a centered, readable flow that expands outward.