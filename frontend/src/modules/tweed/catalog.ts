// Immutable native device identities and reset values.
export const ids: Record<string, string> = {
  "a0fa7c56-0772-4ddd-9320-c2ee254a3c4a": "champ",
  "bc6a9f33-ac11-41f8-973d-0327d4f3e018": "chorus",
  "e11b1dc5-1f7d-42ad-af30-0539b3646b3c": "delay",
  "bf860ad9-cd8a-425b-8049-29211fce237a": "deluxe",
  "1189979a-db5d-4dc1-9228-7bd974d8a8c5": "rack",
  "8d7ff76e-9273-46b6-95d5-3d7bd667fff2": "eq",
  "7ccf016f-e540-4e46-a124-8f19ce5ab2b1": "flanger",
  "6c421302-9602-4ee8-b94a-672aa24cdde4": "pro",
  "50378f09-a919-4dee-9bbe-c242403a52a2": "opto",
  "4c9e667b-932a-42e3-a5d8-a9d9374c9959": "twin"
};
// Only panel controls belong here. The cabinet, mic gains and current
// selections live in the host. A test compares this isolated editor copy
// with collections/tweed-custom/modules/defaults.json.
export const initial: Record<string, Record<string, number>> = {
  "champ": {
    "Volume_Fender57CustomChamp": 5,
    "Input_Fender57CustomChamp": 0
  },
  "chorus": {
    "Rate": 2.94438,
    "Depth": 4.84375,
    "Level": 5.15625,
    "BPMSync": 0,
    "BPMMeter": 3
  },
  "delay": {
    "Delay": 500,
    "Feedback": 40.625,
    "Level": 1.71875,
    "BPMSync": 1,
    "BPMMeter": 6
  },
  "deluxe": {
    "Input_Fender57CustomDeluxe": 0,
    "Bridge_Fender57CustomDeluxe": 0,
    "Tone_Fender57CustomDeluxe": 10.899999618530273,
    "InstVol_Fender57CustomDeluxe": 2,
    "MicVol_Fender57CustomDeluxe": 2,
    "jack": 1
  },
  "rack": {
    "Mode": 4,
    "DelayTime": 500,
    "Feedback": 46.875,
    "Filter": 1830.0584716796875,
    "Mix": 20.625,
    "OutLevel": 1,
    "BPMSync": 1,
    "BPMMeter": 9
  },
  "eq": {
    "Band100": 0,
    "Band200": 0,
    "Band400": 0,
    "Band800": 0,
    "Band1600": 0,
    "Band3200": 0,
    "Band6400": 0,
    "Level": 0,
    "HighQuality": 1
  },
  "flanger": {
    "Rate": 1.71875,
    "Depth": 4.875,
    "Feedback": 6.5625,
    "Level": 5.15625,
    "BPMSync": 0,
    "BPMMeter": 3
  },
  "pro": {
    "Input_FenderCustomPro": 1,
    "Bridge_FenderCustomPro": 0,
    "Presence_FenderCustomPro": 11,
    "Bass_FenderCustomPro": 7.499999523162842,
    "Treble_FenderCustomPro": 10.5,
    "VolInst_FenderCustomPro": 2.4600000381469727,
    "VolMic_FenderCustomPro": 4.5,
    "jack": 1
  },
  "opto": {
    "Rate": 5.747913360595703,
    "Depth": 7.890625,
    "BPMSync": 1,
    "BPMMeter": 6
  },
  "twin": {
    "Input_FenderCustomTwin": 0,
    "Presence_FenderCustomTwin": 2,
    "Bass_FenderCustomTwin": 8,
    "Treble_FenderCustomTwin": 6.5,
    "VolBright_FenderCustomTwin": 5,
    "VolNormal_FenderCustomTwin": 5,
    "jack": 1
  }
};
