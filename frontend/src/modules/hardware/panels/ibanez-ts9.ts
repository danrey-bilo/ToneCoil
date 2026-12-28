import { POWER, dialStyle, instrument } from '../design';

// The index and the projected centre of the printed scale share a datum.
const ts9 = instrument('ibanez-ts9', 1280, 2112);
const face = ts9.page('#222126');
const gesture = {cancelOnEscape:true};
face.dial('Drive',331.701,338.459,dialStyle('ts-drive',288.744,300),gesture);
face.dial('Level',948.299,338.459,dialStyle('ts-level',288.744,300),gesture);
face.dial('Tone',640,555.902,dialStyle('ts-tone',245.267,300),gesture);

// The badge, barrel nuts and hinge pins remain part of the enclosure.
face.control(POWER,'pad',640,1684,790,498,{singlePress:true,filmedTread:true});
export default ts9.design;
