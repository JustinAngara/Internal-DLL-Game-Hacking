import { Link } from 'react-router-dom';
import styled, { css } from 'styled-components';

const toneColor = {
  attack: 'var(--attack)',
  defense: 'var(--defense)',
  misc: 'var(--misc)',
};

const Column = styled.section`
  --tone: ${(p) => toneColor[p.$tone] || 'var(--line-strong)'};
  display: flex;
  flex-direction: column;
`;

const Head = styled.header`
  display: flex;
  flex-direction: column;
  gap: var(--sp-2);
  padding-top: var(--sp-4);
  border-top: 2px solid var(--tone);
  margin-bottom: var(--sp-2);
`;

const SideTag = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.18em;
  text-transform: uppercase;
  color: var(--tone);
`;

const Subtitle = styled.h2`
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 500;
  letter-spacing: -0.01em;
  color: var(--paper);
`;

const Count = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  color: var(--paper-faint);
`;

const EntryTop = styled.span`
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: var(--sp-3);
`;

const EntryIndex = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  color: var(--tone);
`;

const EntryDomain = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--paper-faint);
`;

const EntryName = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-xl);
  font-weight: 500;
  line-height: 1.05;
  letter-spacing: -0.015em;
  color: var(--paper);
  transition: color var(--dur) var(--ease);
`;

const EntryRole = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.03em;
  color: var(--paper-faint);
`;

const EntryBlurb = styled.span`
  margin-top: var(--sp-1);
  font-size: var(--text-sm);
  line-height: var(--leading-snug);
  color: var(--paper-dim);
  max-width: 46ch;
`;

const Entry = styled(Link)`
  display: flex;
  flex-direction: column;
  gap: var(--sp-2);
  padding-block: var(--sp-5);
  border-top: 1px solid var(--line);
  transition: background-color var(--dur) var(--ease);

  &:hover {
    background: var(--ink-hover);
  }

  &:hover ${EntryName} {
    color: var(--bronze-bright);
  }
`;

const Entries = styled.ul`
  display: flex;
  flex-direction: column;

  ${(p) =>
    p.$wide &&
    css`
      display: grid;
      grid-template-columns: 1fr 1fr;
      column-gap: var(--sp-7);

      @media (max-width: 40rem) {
        grid-template-columns: 1fr;
      }
    `}
`;

const ServiceColumn = ({ tone, label, subtitle, services, wide = false }) => (
  <Column $tone={tone}>
    <Head>
      <SideTag>{label}</SideTag>
      <Subtitle>{subtitle}</Subtitle>
      <Count>
        {services.length} {services.length === 1 ? 'service' : 'services'}
      </Count>
    </Head>

    <Entries $wide={wide}>
      {services.map((s) => (
        <li key={s.slug}>
          <Entry to={`/services/${s.slug}`}>
            <EntryTop>
              <EntryIndex>{s.index}</EntryIndex>
              <EntryDomain>{s.domain}</EntryDomain>
            </EntryTop>
            <EntryName>{s.name}</EntryName>
            <EntryRole>{s.role}</EntryRole>
            <EntryBlurb>{s.blurb}</EntryBlurb>
          </Entry>
        </li>
      ))}
    </Entries>
  </Column>
);

export default ServiceColumn;
