import { useEffect, useState } from 'react';
import { send, type Translate } from '../api';
import { Icon } from './Icon';
import { checkRelease } from './release';
import './project-links.css';

export function ProjectLinks({ installed, enabled, tr }: {
  installed?: string; enabled: boolean; tr: Translate;
}) {
  const [version, setVersion] = useState<string>();
  useEffect(() => {
    setVersion(undefined);
    if (!enabled || !installed) return;
    const request = new AbortController();
    const timeout = setTimeout(() => request.abort(), 5000);
    checkRelease(installed, request.signal).then(result => {
      clearTimeout(timeout);
      if (!request.signal.aborted) setVersion(result);
    });
    return () => { clearTimeout(timeout); request.abort(); };
  }, [enabled, installed]);

  const announcement = version && tr('updates.available', { version });
  return <div className="project-links">
    <div role="status">
      {enabled && announcement && <button className="new-release" type="button" data-action="release"
        title={announcement} aria-label={announcement + ' · ' + tr('updates.download')}
        onClick={() => send('openProject', { value: 'release' })}>
        <span className="release-message">{announcement}</span>
        <span className="release-number">{tr('updates.compact', { version })}</span>
        <span className="release-download"><Icon name="download"/>{tr('updates.download')}</span>
      </button>}
    </div>
    <button className="repository" type="button" data-action="repository"
      title={tr('updates.repository')} aria-label={tr('updates.repository')}
      onClick={() => send('openProject', { value: 'repository' })}>
      GitHub <Icon name="external"/>
    </button>
  </div>;
}
