import styled from 'styled-components';

const Heading = styled.div`
  max-width: var(--measure);
  margin-bottom: var(--sp-6);
`;

const Eyebrow = styled.p`
  display: flex;
  align-items: center;
  gap: var(--sp-3);
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.18em;
  text-transform: uppercase;
  color: var(--paper-faint);
  margin-bottom: var(--sp-4);
`;

const IndexMark = styled.span`
  color: var(--bronze);
`;

const Label = styled.span`
  position: relative;
  padding-left: var(--sp-3);

  &::before {
    content: '';
    position: absolute;
    left: 0;
    top: 50%;
    width: 1px;
    height: 0.9em;
    transform: translateY(-50%);
    background: var(--line-strong);
  }
`;

const Title = styled.h2`
  font-family: var(--font-display);
  font-weight: 500;
  font-size: var(--text-xl);
  line-height: var(--leading-tight);
  letter-spacing: -0.015em;
  color: var(--paper);
`;

const Lede = styled.p`
  margin-top: var(--sp-4);
  color: var(--paper-dim);
  font-size: var(--text-md);
  line-height: var(--leading-snug);
  max-width: 54ch;
`;

const SectionHeading = ({ index, eyebrow, title, lede, as = 'h2' }) => (
  <Heading>
    {(index || eyebrow) && (
      <Eyebrow>
        {index && <IndexMark>{index}</IndexMark>}
        {eyebrow && <Label>{eyebrow}</Label>}
      </Eyebrow>
    )}
    <Title as={as}>{title}</Title>
    {lede && <Lede>{lede}</Lede>}
  </Heading>
);

export default SectionHeading;
