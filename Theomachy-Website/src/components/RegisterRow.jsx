import { Link } from 'react-router-dom';
import styled from 'styled-components';

const Index = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--bronze);
  align-self: start;
  padding-top: 0.2em;
`;

const Identity = styled.span`
  display: flex;
  flex-direction: column;
  gap: 0.2em;
`;

const Name = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 500;
  line-height: 1.1;
  letter-spacing: -0.01em;
  color: var(--paper);
  transition: color var(--dur) var(--ease);
`;

const Role = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.04em;
  color: var(--paper-faint);
`;

const Blurb = styled.span`
  color: var(--paper-dim);
  font-size: var(--text-sm);
  line-height: var(--leading-snug);
  max-width: 48ch;
`;

const Domain = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.1em;
  text-transform: uppercase;
  color: var(--paper-dim);
  text-align: right;
`;

const Arrow = styled.span`
  font-size: var(--text-md);
  color: var(--paper-faint);
  justify-self: end;
  transition: transform var(--dur) var(--ease), color var(--dur) var(--ease);
`;

const Row = styled(Link)`
  display: grid;
  grid-template-columns: 3rem minmax(9rem, 0.9fr) minmax(0, 2fr) 7rem 1.5rem;
  align-items: center;
  gap: var(--sp-5);
  padding-block: var(--sp-5);
  border-top: 1px solid var(--line);
  transition: background-color var(--dur) var(--ease);

  &:last-child {
    border-bottom: 1px solid var(--line);
  }

  &:hover {
    background: var(--ink-hover);
  }

  &:hover ${Name} {
    color: var(--bronze-bright);
  }

  &:hover ${Arrow} {
    color: var(--bronze);
    transform: translateX(4px);
  }

  @media (max-width: 60rem) {
    grid-template-columns: 2.5rem 1fr auto 1.5rem;
    gap: var(--sp-4);
    row-gap: var(--sp-2);

    ${Blurb} {
      grid-column: 2 / 4;
      grid-row: 2;
      max-width: none;
    }
  }

  @media (max-width: 36rem) {
    grid-template-columns: 2rem 1fr 1.25rem;
    gap: var(--sp-2) var(--sp-4);
    padding-block: var(--sp-4);

    ${Domain} {
      grid-column: 2;
      grid-row: 2;
      text-align: left;
    }

    ${Blurb} {
      grid-column: 1 / -1;
      grid-row: 3;
    }

    ${Arrow} {
      grid-column: 3;
      grid-row: 1;
    }
  }
`;

const RegisterRow = ({ service }) => (
  <Row to={`/services/${service.slug}`}>
    <Index>{service.index}</Index>

    <Identity>
      <Name>{service.name}</Name>
      <Role>{service.role}</Role>
    </Identity>

    <Blurb>{service.blurb}</Blurb>

    <Domain>{service.domain}</Domain>

    <Arrow aria-hidden="true">→</Arrow>
  </Row>
);

export default RegisterRow;
