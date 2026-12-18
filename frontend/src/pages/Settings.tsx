import { minZoom, maxZoom } from '../board/viewport';
import { languages } from '../i18n';
import { Compare } from '../board/Compare';
import { send, type Live, type Model, type Translate } from '../api';
import { Icon } from '../shared/Icon';
import { AudioSettings } from './AudioSettings';
import './settings.css';

type AdvancedProps = {
  model: Model; tr: Translate; saveCopy(): void; onCheckSound(): void;
};

function Advanced({ model, tr, saveCopy, onCheckSound }: AdvancedProps) {
  return (
    <details className="panel advanced-settings" data-action="advanced" open={!!model.comparison}>
      <summary>
        <Icon name="settings" />
        {tr('settings.advanced')}
        {model.comparison && <small>{tr('compare.active', { side: model.comparison })}</small>}
        <Icon name="down" />
      </summary>
      <div className="advanced-tools">
        <Compare key={model.generation} model={model} tr={tr} saveCopy={saveCopy} />
        <button type="button" data-action="signal-check" aria-haspopup="dialog" onClick={onCheckSound}>
          <Icon name="audio" /><span>{tr('health.titleShort')}</span><Icon name="right" />
        </button>
      </div>
    </details>
  );
}

export function Settings({
  zoom, changeZoom, model, language, live, tr, onLanguageChange,
  saveCopy, onCheckSound, updates, onUpdatesChange
}: AdvancedProps & {
  zoom: number; changeZoom(value: number): void;
  language: string; live?: Live;
  onLanguageChange(value: string): void;
  updates: boolean; onUpdatesChange(value: boolean): void;
}) {
  return (
    <div className="settings-layout">
      <div>
        <section className="panel form">
          <h2><Icon name="settings"/>{tr('settings.interface')}
            {model.clientVersion && <small>ToneCoil {model.clientVersion}</small>}
          </h2>
          <label>
            {tr('common.language')}
            <select data-action="language" value={language} onChange={event => onLanguageChange(event.target.value)}>
              {languages.map(([id, label]) => <option key={id} value={id}>{label}</option>)}
            </select>
          </label>
          {model.languageSaveFailed && <p className="context" role="status">{tr('settings.languageSaveFailed')}</p>}
          <label className="automatic-updates">
            {tr('updates.automatic')}
            <input type="checkbox" checked={updates} onChange={event => onUpdatesChange(event.target.checked)}/>
          </label>
          <div className="zoom-setting" role="group" aria-label={tr('board.zoom')}>
            <span>{tr('board.zoom')}</span>
            <div className="zoom-buttons">
              <button data-action="zoom-out" aria-label={tr('board.zoomOut')} disabled={zoom <= minZoom}
                onClick={() => changeZoom(zoom - .1)}><Icon name="minus"/></button>
              <button data-action="zoom-reset" title={tr('board.resetZoom')} aria-label={tr('board.resetZoom')}
                onClick={() => changeZoom(1)}>{Math.round(zoom * 100)}%</button>
              <button data-action="zoom-in" aria-label={tr('board.zoomIn')} disabled={zoom >= maxZoom}
                onClick={() => changeZoom(zoom + .1)}><Icon name="plus"/></button>
            </div>
          </div>
        </section>
        <Advanced model={model} tr={tr} saveCopy={saveCopy} onCheckSound={onCheckSound} />
        <section className="panel form">
          <h2><Icon name="library"/>{tr('settings.library')}</h2>
          <div className="tools">
            <button onClick={() => send('audio')}>{tr('library.importNamWav')}</button>
            <button onClick={() => send('audioFolder')}>{tr('settings.namWavFolder')}</button>
            <button onClick={() => send('refresh')}>{tr('settings.refresh')}</button>
          </div>
          <details className="compatibility-help">
            <summary>{tr('preset.compatibility')}</summary>
            <p>{tr('preset.formatHelp')}</p>
            <p>{tr('preset.dawCopy')}</p>
            <p>{tr('preset.exportHint')}</p>
          </details>
        </section>
      </div>
      <section className="panel form">
        <h2><Icon name="audio"/>{tr('audio.audioDevice')}</h2>
        <dl className="audio-stats">
          <div><dt>{tr('settings.rate')}</dt>
            <dd>{live?.rate ? Number((live.rate / 1000).toFixed(3)) + ' kHz' : '—'}</dd>
          </div>
          <div><dt>{tr('levels.dspLoad')}</dt>
            <dd>{live && live.dsp >= 0 ? live.dsp.toFixed(1) + '%' : '—'}</dd>
          </div>
        </dl>
        {model.device ? <AudioSettings device={model.device} tr={tr} /> :
          <p className="context">{tr('settings.hostDeviceHint')}</p>}
      </section>
    </div>
  );
}
