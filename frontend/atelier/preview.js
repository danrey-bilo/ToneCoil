// Silent preview transport. Never forwards commands to the operating system.
window.__JUCE__={ backend:{
  addEventListener(name){ return [name,0]; },
  removeEventListener(){},
  emitEvent(name,command){
    if(name==='command')window.dispatchEvent(new CustomEvent('studio-edit',{detail:command}));
  }
}};
