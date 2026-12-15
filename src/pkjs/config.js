module.exports = [
  { "type": "heading", "defaultValue": "Tide" },
  { "type": "text", "defaultValue": "The time drifts a few minutes ahead and behind, like a tide." },
  {
    "type": "section",
    "items": [
      { "type": "heading", "defaultValue": "Appearance" },
      { "type": "color", "messageKey": "BackgroundColor", "defaultValue": "0xFFFFFF", "label": "Background colour" },
      { "type": "color", "messageKey": "TextColor", "defaultValue": "0x000000", "label": "Text colour" },
      {
        "type": "select",
        "messageKey": "Font",
        "defaultValue": "0",
        "label": "Font",
        "options": [
          { "label": "Bitham Bold", "value": "0" },
          { "label": "Bitham Light", "value": "1" },
          { "label": "Bitham Numbers", "value": "2" },
          { "label": "Roboto Bold", "value": "3" },
          { "label": "LECO (digital)", "value": "4" },
          { "label": "Gothic Bold", "value": "5" }
        ]
      }
    ]
  },
  { "type": "submit", "defaultValue": "Save" }
];
