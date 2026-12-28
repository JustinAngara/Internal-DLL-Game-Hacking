import { Link } from 'react-router-dom';
import styled from 'styled-components';
import { serviceBySlug } from '../data/services.js';
import SectionHeading from '../components/SectionHeading.jsx';
import Pipeline from '../components/Pipeline.jsx';

const steps = [
  {
    n: '01',
    slug: 'themis',
    title: 'A session opens on the server’s terms',
    text: 'Aegis reaches Themis and a session is created. A key exchange establishes a shared secret, and the session enters its first state. From here the server, not the client, decides what happens next.',
  },
  {
    n: '02',
    slug: 'aegis',
    title: 'The client earns each step',
    text: 'Aegis walks register → login → attest. Every message is sealed and bound to the session; a replay or a bad authentication tag collapses the session instead of advancing it. Trust is granted one step at a time, never assumed.',
  },
  {
    n: '03',
    slug: 'themis',
    title: 'Attested: the build is sealed and released',
    text: 'Only once the session is attested does Themis seal the build for this one recipient and release it. The envelope is bound to that session and is meaningless to anyone else.',
  },
  {
    n: '04',
    slug: 'hermes',
    title: 'The load: data becomes a running module',
    text: 'Aegis opens the envelope in memory and hands the bytes to Hermes, which maps the core module into the target process by hand — no loadable image ever touches the disk.',
  },
  {
    n: '05',
    slug: 'neoptolemus',
    title: 'The module runs inside the target',
    text: 'Neoptolemus runs as an in-memory module inside the target, its feature subsystems built on a small SDK and wrapped in its own protective layer. The delivery path is complete.',
  },
];

const outside = ['argus', 'hygieia', 'erebus'];

const Page = styled.section`
  padding-top: var(--sp-2);
`;

const PipelineWrap = styled.div`
  margin-block: var(--sp-6) var(--sp-8);
`;

const Steps = styled.ol`
  display: flex;
  flex-direction: column;
  border-top: 1px solid var(--line);
`;

const Step = styled.li`
  display: grid;
  grid-template-columns: minmax(10rem, 0.5fr) minmax(0, 1.5fr);
  gap: var(--sp-6);
  padding-block: var(--sp-6);
  border-bottom: 1px solid var(--line);

  @media (max-width: 54rem) {
    grid-template-columns: 1fr;
    gap: var(--sp-3);
  }
`;

const StepHead = styled.div`
  display: flex;
  align-items: baseline;
  gap: var(--sp-4);
`;

const StepNum = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-md);
  color: var(--bronze);
`;

const StepActor = styled(Link)`
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 500;
  color: var(--paper);
  transition: color var(--dur) var(--ease);

  &:hover {
    color: var(--bronze-bright);
  }
`;

const StepBody = styled.div`
  max-width: 54ch;
`;

const StepTitle = styled.h2`
  font-family: var(--font-display);
  font-weight: 500;
  font-size: var(--text-md);
  color: var(--paper);
  margin-bottom: var(--sp-3);
  letter-spacing: -0.01em;
`;

const StepText = styled.p`
  color: var(--paper-dim);
`;

const Outside = styled.section`
  margin-top: var(--sp-9);
`;

const OutsideGrid = styled.div`
  margin-top: var(--sp-6);
  display: grid;
  grid-template-columns: repeat(3, 1fr);
  gap: var(--sp-4);

  @media (max-width: 54rem) {
    grid-template-columns: 1fr;
  }
`;

const OutsideCard = styled(Link)`
  display: flex;
  flex-direction: column;
  gap: var(--sp-2);
  padding: var(--sp-6);
  background: var(--ink-raised);
  border: 1px solid var(--line);
  border-radius: var(--radius-lg);
  transition: border-color var(--dur) var(--ease),
    background-color var(--dur) var(--ease);

  &:hover {
    border-color: var(--bronze-dim);
    background: var(--ink-hover);
  }
`;

const OutsideDomain = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-xs);
  letter-spacing: 0.14em;
  text-transform: uppercase;
  color: var(--bronze);
`;

const OutsideName = styled.span`
  font-family: var(--font-display);
  font-size: var(--text-lg);
  font-weight: 500;
  color: var(--paper);
`;

const OutsideRole = styled.span`
  font-family: var(--font-mono);
  font-size: var(--text-sm);
  color: var(--paper-dim);
`;

const OutsideText = styled.span`
  margin-top: var(--sp-2);
  font-size: var(--text-sm);
  color: var(--paper-dim);
  line-height: var(--leading-snug);
`;

const Architecture = () => (
  <Page>
    <SectionHeading
      eyebrow="Architecture"
      title="How a build moves from server to running module."
      lede="The delivery components form a single, fail-closed line. Three more sit outside it — the anti-cheat it is tested against, the tooling that keeps it honest, and the kernel driver beneath."
      as="h1"
    />

    <PipelineWrap>
      <Pipeline />
    </PipelineWrap>

    <Steps>
      {steps.map((step) => {
        const s = serviceBySlug(step.slug);
        return (
          <Step key={step.n}>
            <StepHead>
              <StepNum>{step.n}</StepNum>
              <StepActor to={`/services/${s.slug}`}>{s.name}</StepActor>
            </StepHead>
            <StepBody>
              <StepTitle>{step.title}</StepTitle>
              <StepText>{step.text}</StepText>
            </StepBody>
          </Step>
        );
      })}
    </Steps>

    <Outside>
      <SectionHeading
        index="06"
        eyebrow="Outside the line"
        title="Detection, tooling, and the kernel."
        as="h2"
      />
      <OutsideGrid>
        {outside.map((slug) => {
          const s = serviceBySlug(slug);
          return (
            <OutsideCard key={slug} to={`/services/${s.slug}`}>
              <OutsideDomain>{s.domain}</OutsideDomain>
              <OutsideName>{s.name}</OutsideName>
              <OutsideRole>{s.role}</OutsideRole>
              <OutsideText>{s.summary}</OutsideText>
            </OutsideCard>
          );
        })}
      </OutsideGrid>
    </Outside>
  </Page>
);

export default Architecture;
