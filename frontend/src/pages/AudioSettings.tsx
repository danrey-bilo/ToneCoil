import { send, type Device, type Translate } from '../api';
export function AudioSettings({ device, tr }: { device: Device; tr: Translate }) {
  const portName = (name: string) => {
    // Only the generic JUCE labels are translated. Preserve driver and ASIO port names.
    const generic = /^(Input|Output) channel (\d+)$/.exec(name);
    return generic ? tr(generic[1] === 'Input' ? 'audio.inputChannel' : 'audio.outputChannel', { n: generic[2] }) : name;
  };
  const outputs = device.outPorts?.filter(port => port.active) ?? [];
  const outputReady = device.outputReady ?? Boolean(device.output && outputs.length);
  const asio = device.type === 'ASIO';
  const outputHint = asio && !device.outputs?.length ? 'audio.noAsioDriver' : 'audio.noActiveOutput';
  const select = (
    name: string,
    value: string | number | undefined,
    values: (string | number)[],
    onChange: (value: string) => void
  ) => (
    <label>
      {name}
      <select
        value={value ?? ''}
        onChange={(e) => onChange(e.target.value)}>
        {values.map((v) => (
          <option key={v} value={v}>
            {v || '—'}
          </option>
        ))}
      </select>
    </label>
  );
  return (
    <>
      {select(tr('audio.driver'), device.type, device.types, value => send('device', { key: 'type', value }))}
      {device.separate && select(tr('common.input'), device.input, ['', ...(device.inputs ?? [])],
        value => send('device', { key: 'input', value }))}
      {select(device.separate ? tr('common.output') : tr('audio.device'), device.output, [
        '',
        ...(device.outputs ?? [])
      ], value => send('device', { key: 'output', value }))}
      {device.rates && select(tr('audio.sampleRateHz'), device.rate, device.rates,
        value => send('device', { key: 'rate', value: Number(value) }))}
      {device.buffers &&
        select(tr('audio.bufferSamples'), device.buffer, device.buffers,
          value => send('device', { key: 'buffer', value: Number(value) }))}
      {(['inPorts', 'outPorts'] as const).map((key) =>
        device[key]?.length ? (
          <fieldset key={key}>
            <legend>
              {key === 'inPorts'
                ? tr('audio.inputChannels')
                : tr('audio.outputChannels')}
            </legend>
            {key === 'outPorts' && <p>{tr('audio.channelLimit')}</p>}
            {device[key].map((p, i) => (
              <label key={i}>
                <input type={key === 'inPorts' ? 'radio' : 'checkbox'} name={key} checked={p.active}
                  disabled={key === 'outPorts' && p.active && outputs.length === 1}
                  onChange={() => send('device', { key, value: i })} />
                {portName(p.name)}
                {key === 'outPorts' && !p.active && outputs.length >= 2 &&
                  <small>{tr('audio.replaceOutput', { next: portName(p.name), old: portName(outputs[0].name) })}</small>}
              </label>
            ))}
          </fieldset>
        ) : null
      )}
      <div className="tools">
        <button disabled={!outputReady} onClick={() => send('device', { key: 'test' })}>{tr('audio.testOutput')}</button>
        {!outputReady && <small role="status">{tr(outputHint)}</small>}
        {device.panel && (
          <button onClick={() => send('device', { key: 'panel' })}>{tr('audio.driverControlPanel')}</button>
        )}
      </div>
      {asio && (
        <small>
          <img src="asio.png" width={76} alt={tr('audio.asioCompatible')} /> {tr('audio.asioTrademark')}
        </small>
      )}
    </>
  );
}
