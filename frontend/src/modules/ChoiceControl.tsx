import { useState } from 'react';
import type { Field, Translate } from '../api';
import { Dialog } from '../shared/Dialog';

export function ChoiceControl({
  field,
  items,
  label,
  update,
  tr
}: {
  field: Field;
  items: string[];
  label: string;
  update(value: number): void;
  tr: Translate;
}) {
  const [open, setOpen] = useState(false);
  const [search, setSearch] = useState('');
  const [page, setPage] = useState(0);
  const limit = 48;
  if (items.length <= 24) {
    return (
      <select aria-labelledby={label} value={field.value} onChange={(event) => update(+event.target.value)}>
        {items.map((item, index) => (
          <option key={index} value={index}>
            {item}
          </option>
        ))}
      </select>
    );
  }
  const term = search.trim().toLocaleLowerCase();
  const matches = open
    ? items
        .map((name, index) => ({ name, index }))
        .filter((item) => item.name.toLocaleLowerCase().includes(term))
    : [];
  const first = page * limit,
    last = Math.min(matches.length, first + limit);
  return (
    <>
      <button
        className="tc-library-choice"
        aria-haspopup="dialog"
        aria-label={field.name + ' · ' + items[field.value]}
        onClick={() => {
          setSearch('');
          setPage(Math.floor(field.value / limit));
          setOpen(true);
        }}>
        <span>{items[field.value]}</span>
        <span aria-hidden="true">⌄</span>
      </button>
      {open && (
        <Dialog tr={tr} title={field.name} close={() => setOpen(false)}>
          <div className="tc-choice-list">
            <input
              type="search"
              data-dialog-entry
              aria-label={tr('controls.searchChoices')}
              placeholder={tr('controls.searchByName')}
              value={search}
              onChange={(event) => {
                setSearch(event.target.value);
                setPage(0);
              }}
            />
            {matches.length > 0 ? (
              <>
                <div className="tc-choice-results" key={page + ':' + term}>
                  {matches.slice(first, last).map(({ name, index }) => (
                    <button
                      type="button"
                      key={index}
                      aria-pressed={field.value === index}
                      onClick={() => {
                        update(index);
                        setOpen(false);
                      }}>
                      <span>{name}</span>
                      {field.value === index && <span aria-hidden="true">✓</span>}
                    </button>
                  ))}
                </div>
                {matches.length > limit && (
                  <div className="tc-choice-pages">
                    <button
                      type="button"
                      disabled={page === 0}
                      onClick={() => setPage((v) => v - 1)}
                      aria-label={tr('controls.previousPage')}>
                      ←
                    </button>
                    <span>
                      {first + 1}–{last} / {matches.length}
                    </span>
                    <button
                      type="button"
                      disabled={last === matches.length}
                      onClick={() => setPage((v) => v + 1)}
                      aria-label={tr('controls.nextPage')}>
                      →
                    </button>
                  </div>
                )}
              </>
            ) : (
              <p>{tr('controls.noMatches')}</p>
            )}
          </div>
        </Dialog>
      )}
    </>
  );
}
